#include "MediLogEngine.h"

#include <chrono>
#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: MediLogEngine <log-file> [worker-threads] [--json <output>] [--txt <output>]\n";
        return 1;
    }

    const std::string filePath = argv[1];
    std::size_t workerThreads = 4;
    std::string jsonOutput;
    std::string txtOutput;

    int argIdx = 2;
    if (argIdx < argc && argv[argIdx][0] != '-') {
        try {
            int threads = std::stoi(argv[argIdx]);
            if (threads <= 0) {
                std::cerr << "Error: Worker count must be greater than zero.\n";
                return 1;
            }
            workerThreads = static_cast<std::size_t>(threads);
            argIdx++;
        } catch (const std::exception&) {
            // Not a number, maybe it's a flag
        }
    }

    while (argIdx < argc) {
        std::string arg = argv[argIdx];
        if (arg == "--json") {
            if (argIdx + 1 < argc) {
                jsonOutput = argv[++argIdx];
            } else {
                std::cerr << "Error: --json requires an output file path.\n";
                return 1;
            }
        } else if (arg == "--txt") {
            if (argIdx + 1 < argc) {
                txtOutput = argv[++argIdx];
            } else {
                std::cerr << "Error: --txt requires an output file path.\n";
                return 1;
            }
        } else {
            std::cerr << "Error: Unknown argument: " << arg << "\n";
            return 1;
        }
        argIdx++;
    }

    try {
        MediLogEngine engine;

        const auto start = std::chrono::steady_clock::now();

        DiagnosticMetrics metrics = engine.processLogFileAsync(
            filePath,
            workerThreads
        );

        const auto end = std::chrono::steady_clock::now();
        const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        if (metrics.totalProcessedLines == 0) {
            std::cout << "Warning: Log file contains no records.\n";
        }

        if (jsonOutput.empty() && txtOutput.empty()) {
            engine.printDiagnosticReport(metrics);
        } else {
            if (!jsonOutput.empty()) {
                engine.exportJsonReport(metrics, jsonOutput);
            }
            if (!txtOutput.empty()) {
                engine.exportTextReport(metrics, txtOutput);
            }
        }

        std::cout << "\nProcessing Time  : " << elapsed.count() << " ms\n";

    } catch (const std::exception& exception) {
        std::cerr << "Error: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}