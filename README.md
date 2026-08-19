# MediLog Engine
**Multithreaded Medical System Log Analyzer**

MediLog Engine is a high-performance C++17 command-line tool designed to parse, validate, and aggregate diagnostic telemetry logs from medical device hardware components.

By leveraging asynchronous chunk processing (`std::async`), thread-safe mutex accumulation, and scalable worker thread configuration, MediLog Engine quickly processes millions of log lines while keeping memory footprint low.

## Features
- **Multithreaded Architecture**: Configurable worker threads process large log files in independent 10,000-line chunks.
- **Robust Validation**: Detects malformed records, missing severity levels, and empty messages to maintain diagnostic accuracy.
- **Detailed Aggregation**: Tracks occurrences of INFO, WARN, ERROR, and FATAL events, plus subsystem-specific hardware errors (e.g., `MOD_ECG_SENSOR`, `MOD_IMAGING_CT`).
- **Flexible Reporting**: Outputs human-readable diagnostic summaries to the CLI and can export `.txt` or structured `.json` reports.

## Technology Stack
- C++17
- STL (`std::async`, `std::future`, `std::mutex`, `std::string_view`)
- CMake (Build System)
- MinGW-w64 (GCC Compiler)
- GoogleTest (Testing Framework)

## Architecture
```
Log File -> Chunking (10k lines) -> Async Workers (Parse & Validate) -> Metrics Aggregation (Mutex) -> Reports (JSON/TXT/CLI)
```

## Build Instructions

```bash
git clone <repository>
cd MediLog-Engine

mkdir build
cd build

cmake -G "MinGW Makefiles" ..
cmake --build .
```

## Run Instructions

Basic CLI execution:
```bash
./MediLogEngine.exe ../sample_data/sample_telemetry.log
```

Specify worker threads (e.g., 8 workers):
```bash
./MediLogEngine.exe ../sample_data/sample_telemetry.log 8
```

Export JSON and TXT reports:
```bash
./MediLogEngine.exe ../sample_data/sample_telemetry.log 4 --json ../reports/report.json --txt ../reports/report.txt
```

## Testing
Unit and integration tests are built with GoogleTest.
```bash
cmake --build build
ctest --test-dir build --output-on-failure
```

## Benchmarks
A fast C++ log generator (`LogGenerator.exe`) and PowerShell benchmark runner are included in the `tools` and `benchmarks` directories. 
*(Run `.\build\LogGenerator.exe 500000 sample.log` manually or let `run_benchmarks.ps1` generate it to measure your system's performance!)*

| Dataset | Workers | Time | Throughput | Speedup |
|---------|---------|------|------------|---------|
| 100K    | 1       | -    | -          | 1.00x   |
| 100K    | 4       | -    | -          | -       |
| 500K    | 1       | -    | -          | 1.00x   |
| 500K    | 8       | -    | -          | -       |

## License
MIT License
