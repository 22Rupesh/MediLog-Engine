#pragma once

#include <cstddef>
#include <future>
#include <mutex>
#include <string>
#include <string_view>
#include <map>
#include <vector>

enum class LogSeverity {
    INFO,
    WARN,
    ERROR,
    FATAL,
    UNKNOWN
};

struct LogRecord {
    std::string timestamp;
    LogSeverity severity{LogSeverity::UNKNOWN};
    std::string subsystemTag;
    std::string message;
    bool valid{false};
};

struct FatalAlert {
    std::string timestamp;
    std::string subsystem;
    std::string message;
};

struct DiagnosticMetrics {
    std::size_t totalProcessedLines{0};
    
    std::size_t validLineCount{0};
    std::size_t invalidLineCount{0};
    std::size_t unknownSeverityCount{0};

    std::size_t infoCount{0};
    std::size_t warnCount{0};
    std::size_t errorCount{0};
    std::size_t fatalCount{0};

    std::map<std::string, std::size_t> errorCountByModule;

    std::vector<std::string> criticalFatalAlerts;
    std::vector<FatalAlert> fatalAlertRecords;
};

class MediLogEngine {
public:
    MediLogEngine() = default;
    ~MediLogEngine() = default;

    DiagnosticMetrics processLogFileAsync(
        const std::string& filePath,
        std::size_t workerThreads = 4
    );

    static LogRecord parseSingleLine(std::string_view line);

    void printDiagnosticReport(
        const DiagnosticMetrics& metrics
    ) const;

    bool exportJsonReport(
        const DiagnosticMetrics& metrics,
        const std::string& outputPath
    ) const;

    bool exportTextReport(
        const DiagnosticMetrics& metrics,
        const std::string& outputPath
    ) const;

private:
    void processChunk(
        const std::vector<std::string>& lineChunk,
        DiagnosticMetrics& sharedMetrics
    );

    static LogSeverity stringToSeverity(
        std::string_view severityStr
    );

    std::mutex m_metricsMutex;
};