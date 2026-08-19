#include "MediLogEngine.h"

#include <fstream>
#include <iostream>

namespace {
    std::string escapeJsonString(const std::string& input) {
        std::string output;
        output.reserve(input.length());
        for (char c : input) {
            switch (c) {
                case '"': output += "\\\""; break;
                case '\\': output += "\\\\"; break;
                case '\b': output += "\\b"; break;
                case '\f': output += "\\f"; break;
                case '\n': output += "\\n"; break;
                case '\r': output += "\\r"; break;
                case '\t': output += "\\t"; break;
                default:
                    if ('\x00' <= c && c <= '\x1f') {
                        char buf[7];
                        snprintf(buf, sizeof(buf), "\\u%04x", c);
                        output += buf;
                    } else {
                        output += c;
                    }
            }
        }
        return output;
    }
}

bool MediLogEngine::exportJsonReport(
    const DiagnosticMetrics& metrics,
    const std::string& outputPath
) const {
    std::ofstream out(outputPath);
    if (!out.is_open()) {
        std::cerr << "Error: Unable to write JSON report.\n";
        return false;
    }

    out << "{\n";
    out << "    \"totalProcessedLines\": " << metrics.totalProcessedLines << ",\n";
    out << "    \"validLines\": " << metrics.validLineCount << ",\n";
    out << "    \"invalidLines\": " << metrics.invalidLineCount << ",\n";
    out << "    \"unknownSeverity\": " << metrics.unknownSeverityCount << ",\n";
    
    out << "    \"severity\": {\n";
    out << "        \"INFO\": " << metrics.infoCount << ",\n";
    out << "        \"WARN\": " << metrics.warnCount << ",\n";
    out << "        \"ERROR\": " << metrics.errorCount << ",\n";
    out << "        \"FATAL\": " << metrics.fatalCount << "\n";
    out << "    },\n";

    out << "    \"subsystemErrors\": {\n";
    auto it = metrics.errorCountByModule.begin();
    while (it != metrics.errorCountByModule.end()) {
        out << "        \"" << escapeJsonString(it->first) << "\": " << it->second;
        auto next = it;
        ++next;
        if (next != metrics.errorCountByModule.end()) {
            out << ",\n";
        } else {
            out << "\n";
        }
        it = next;
    }
    out << "    },\n";

    out << "    \"criticalAlerts\": [\n";
    for (size_t i = 0; i < metrics.fatalAlertRecords.size(); ++i) {
        const auto& alert = metrics.fatalAlertRecords[i];
        out << "        {\n";
        out << "            \"timestamp\": \"" << escapeJsonString(alert.timestamp) << "\",\n";
        out << "            \"subsystem\": \"" << escapeJsonString(alert.subsystem) << "\",\n";
        out << "            \"message\": \"" << escapeJsonString(alert.message) << "\"\n";
        out << "        }";
        if (i + 1 < metrics.fatalAlertRecords.size()) {
            out << ",\n";
        } else {
            out << "\n";
        }
    }
    out << "    ]\n";
    out << "}\n";

    return true;
}
