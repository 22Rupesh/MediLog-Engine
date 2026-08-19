#include "MediLogEngine.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

std::string trim(const std::string& value) {
    const std::size_t first = value.find_first_not_of(" \t\r\n");

    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

bool extractToken(
    std::string_view line,
    std::size_t& position,
    std::string& token
) {
    while (position < line.size() && line[position] == ' ') {
        ++position;
    }

    if (position >= line.size() || line[position] != '[') {
        return false;
    }

    const std::size_t end = line.find(']', position);

    if (end == std::string_view::npos) {
        return false;
    }

    token = std::string(line.substr(
        position + 1,
        end - position - 1
    ));

    position = end + 1;

    return true;
}

} // namespace

LogSeverity MediLogEngine::stringToSeverity(
    std::string_view severityStr
) {
    if (severityStr == "INFO") {
        return LogSeverity::INFO;
    }

    if (severityStr == "WARN") {
        return LogSeverity::WARN;
    }

    if (severityStr == "ERROR") {
        return LogSeverity::ERROR;
    }

    if (severityStr == "FATAL") {
        return LogSeverity::FATAL;
    }

    return LogSeverity::UNKNOWN;
}

LogRecord MediLogEngine::parseSingleLine(
    std::string_view line
) {
    LogRecord record;
    record.valid = false;

    std::size_t position = 0;

    std::string timestamp;
    std::string severity;
    std::string subsystem;

    // Check for malformed line starting condition
    if (line.empty()) {
        return record;
    }

    if (!extractToken(line, position, timestamp)) {
        return record;
    }

    if (!extractToken(line, position, severity)) {
        return record;
    }

    if (!extractToken(line, position, subsystem)) {
        return record;
    }

    while (position < line.size() && line[position] == ' ') {
        ++position;
    }

    std::string message = trim(std::string(line.substr(position)));

    record.timestamp = std::move(timestamp);
    record.severity = stringToSeverity(severity);
    record.subsystemTag = std::move(subsystem);
    record.message = std::move(message);
    
    // Validation rules
    if (record.subsystemTag.empty() || record.message.empty()) {
        record.valid = false;
    } else if (record.severity == LogSeverity::UNKNOWN) {
        record.valid = false; // Note: counts as unknown severity, not invalid format generally, but PRD sets valid=false
    } else {
        record.valid = true;
    }

    return record;
}

void MediLogEngine::processChunk(
    const std::vector<std::string>& lineChunk,
    DiagnosticMetrics& sharedMetrics
) {
    DiagnosticMetrics localMetrics;

    for (const std::string& line : lineChunk) {
        ++localMetrics.totalProcessedLines;

        LogRecord record = parseSingleLine(line);
        
        if (record.severity == LogSeverity::UNKNOWN && !record.timestamp.empty() && !record.subsystemTag.empty() && !record.message.empty()) {
             // It parsed well, but severity is unknown
             ++localMetrics.unknownSeverityCount;
        } else if (!record.valid) {
             ++localMetrics.invalidLineCount;
        }

        if (record.valid) {
            ++localMetrics.validLineCount;
            switch (record.severity) {
            case LogSeverity::INFO:
                ++localMetrics.infoCount;
                break;

            case LogSeverity::WARN:
                ++localMetrics.warnCount;
                break;

            case LogSeverity::ERROR:
                ++localMetrics.errorCount;
                ++localMetrics.errorCountByModule[
                    record.subsystemTag
                ];
                break;

            case LogSeverity::FATAL:
                ++localMetrics.fatalCount;

                localMetrics.criticalFatalAlerts.push_back(
                    "[" + record.timestamp + "] [" +
                    record.subsystemTag + "] " +
                    record.message
                );
                
                localMetrics.fatalAlertRecords.push_back({
                    record.timestamp,
                    record.subsystemTag,
                    record.message
                });

                break;

            case LogSeverity::UNKNOWN:
                break;
            }
        }
    }

    {
        std::lock_guard<std::mutex> lock(m_metricsMutex);

        sharedMetrics.totalProcessedLines += localMetrics.totalProcessedLines;
        sharedMetrics.validLineCount += localMetrics.validLineCount;
        sharedMetrics.invalidLineCount += localMetrics.invalidLineCount;
        sharedMetrics.unknownSeverityCount += localMetrics.unknownSeverityCount;

        sharedMetrics.infoCount += localMetrics.infoCount;
        sharedMetrics.warnCount += localMetrics.warnCount;
        sharedMetrics.errorCount += localMetrics.errorCount;
        sharedMetrics.fatalCount += localMetrics.fatalCount;

        for (const auto& [module, count] : localMetrics.errorCountByModule) {
            sharedMetrics.errorCountByModule[module] += count;
        }

        sharedMetrics.criticalFatalAlerts.insert(
            sharedMetrics.criticalFatalAlerts.end(),
            localMetrics.criticalFatalAlerts.begin(),
            localMetrics.criticalFatalAlerts.end()
        );
        
        sharedMetrics.fatalAlertRecords.insert(
            sharedMetrics.fatalAlertRecords.end(),
            localMetrics.fatalAlertRecords.begin(),
            localMetrics.fatalAlertRecords.end()
        );
    }
}

DiagnosticMetrics MediLogEngine::processLogFileAsync(
    const std::string& filePath,
    std::size_t workerThreads
) {
    if (workerThreads == 0) {
        throw std::invalid_argument(
            "workerThreads must be greater than zero."
        );
    }

    std::ifstream inputFile(filePath);

    if (!inputFile.is_open()) {
        throw std::runtime_error(
            "Unable to open log file: " + filePath
        );
    }

    DiagnosticMetrics metrics;

    constexpr std::size_t CHUNK_SIZE = 10000;

    std::vector<std::future<void>> futures;
    std::vector<std::string> chunk;

    chunk.reserve(CHUNK_SIZE);

    std::string line;

    while (std::getline(inputFile, line)) {
        chunk.push_back(std::move(line));

        if (chunk.size() == CHUNK_SIZE) {
            auto chunkCopy = std::move(chunk);

            futures.push_back(
                std::async(
                    std::launch::async,
                    [this,
                     chunkData = std::move(chunkCopy),
                     &metrics]() mutable {
                        processChunk(
                            chunkData,
                            metrics
                        );
                    }
                )
            );

            chunk = {};
            chunk.reserve(CHUNK_SIZE);

            if (futures.size() >= workerThreads) {
                futures.front().get();
                futures.erase(futures.begin());
            }
        }
    }

    if (!chunk.empty()) {
        futures.push_back(
            std::async(
                std::launch::async,
                [this,
                 chunkData = std::move(chunk),
                 &metrics]() mutable {
                    processChunk(
                        chunkData,
                        metrics
                    );
                }
            )
        );
    }

    for (auto& future : futures) {
        future.get();
    }

    return metrics;
}

void MediLogEngine::printDiagnosticReport(
    const DiagnosticMetrics& metrics
) const {
    std::cout
        << "\n========================================\n"
        << "       MediLog Engine Health Report\n"
        << "========================================\n\n";

    std::cout
        << "Processing Summary\n"
        << "------------------\n";
    std::cout << "Total Lines       : " << metrics.totalProcessedLines << '\n';
    std::cout << "Valid Lines       : " << metrics.validLineCount << '\n';
    std::cout << "Invalid Lines     : " << metrics.invalidLineCount << '\n';
    std::cout << "Unknown Severity  : " << metrics.unknownSeverityCount << '\n';

    std::cout
        << "\nSeverity Summary\n"
        << "----------------\n";

    std::cout << "INFO              : " << metrics.infoCount << '\n';
    std::cout << "WARN              : " << metrics.warnCount << '\n';
    std::cout << "ERROR             : " << metrics.errorCount << '\n';
    std::cout << "FATAL             : " << metrics.fatalCount << '\n';

    std::cout
        << "\nSubsystem Errors\n"
        << "----------------\n";

    for (const auto& [module, count] : metrics.errorCountByModule) {
        std::cout << module << " : " << count << '\n';
    }

    std::cout
        << "\nCritical Alerts\n"
        << "---------------\n";

    if (metrics.criticalFatalAlerts.empty()) {
        std::cout << "No FATAL alerts detected.\n";
    } else {
        for (const std::string& alert :
             metrics.criticalFatalAlerts) {
            std::cout << "[FATAL] " << alert << '\n';
        }
    }

    std::cout
        << "\n========================================\n";
}