#include "MediLogEngine.h"

#include <fstream>
#include <iostream>
#include <iomanip>

bool MediLogEngine::exportTextReport(
    const DiagnosticMetrics& metrics,
    const std::string& outputPath
) const {
    std::ofstream out(outputPath);
    if (!out.is_open()) {
        std::cerr << "Error: Unable to write TXT report.\n";
        return false;
    }

    out << "========================================\n";
    out << "       MediLog Engine Health Report\n";
    out << "========================================\n\n";

    out << "Processing Summary\n";
    out << "------------------\n";
    out << std::left << std::setw(18) << "Total Lines" << ": " << metrics.totalProcessedLines << "\n";
    out << std::left << std::setw(18) << "Valid Lines" << ": " << metrics.validLineCount << "\n";
    out << std::left << std::setw(18) << "Invalid Lines" << ": " << metrics.invalidLineCount << "\n";
    out << std::left << std::setw(18) << "Unknown Severity" << ": " << metrics.unknownSeverityCount << "\n\n";

    out << "Severity Summary\n";
    out << "----------------\n";
    out << std::left << std::setw(18) << "INFO" << ": " << metrics.infoCount << "\n";
    out << std::left << std::setw(18) << "WARN" << ": " << metrics.warnCount << "\n";
    out << std::left << std::setw(18) << "ERROR" << ": " << metrics.errorCount << "\n";
    out << std::left << std::setw(18) << "FATAL" << ": " << metrics.fatalCount << "\n\n";

    out << "Subsystem Errors\n";
    out << "----------------\n";
    for (const auto& [module, count] : metrics.errorCountByModule) {
        out << std::left << std::setw(18) << module << ": " << count << "\n";
    }
    out << "\n";

    out << "Critical Alerts\n";
    out << "---------------\n";
    for (const auto& alert : metrics.fatalAlertRecords) {
        out << "[FATAL] " << alert.subsystem << "\n";
        out << alert.message << "\n\n";
    }

    out << "========================================\n";

    return true;
}
