#include "MediLogEngine.h"

#include <chrono>
#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr
            << "Usage: MediLogEngine <log-file> [worker-threads]\n";

        return 1;
    }

    const std::string filePath = argv[1];

    std::size_t workerThreads = 4;

    if (argc >= 3) {
        workerThreads =
            static_cast<std::size_t>(
                std::stoul(argv[2])
            );
    }

    try {
        MediLogEngine engine;

        const auto start =
            std::chrono::steady_clock::now();

        DiagnosticMetrics metrics =
            engine.processLogFileAsync(
                filePath,
                workerThreads
            );

        const auto end =
            std::chrono::steady_clock::now();

        const auto elapsed =
            std::chrono::duration_cast<
                std::chrono::milliseconds
            >(end - start);

        engine.printDiagnosticReport(metrics);

        std::cout
            << "\nProcessing Time  : "
            << elapsed.count()
            << " ms\n";

    } catch (const std::exception& exception) {
        std::cerr
            << "Error: "
            << exception.what()
            << '\n';

        return 1;
    }

    return 0;
}