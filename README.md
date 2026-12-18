# MediLog Engine
**High-Performance Multithreaded Medical System Log Analyzer**

MediLog Engine is a C++17 command-line tool designed to parse, validate, and aggregate diagnostic telemetry logs from medical device hardware components (like CT Scanners, ECG Sensors, and Cooling Systems). 

It leverages **asynchronous chunk processing** (`std::async`) and **thread-safe mutex accumulation** to quickly process millions of log lines while keeping the memory footprint low. 

---

## ðŸš€ Key Technical Features
- **Multithreaded Architecture**: Configurable worker threads process large log files in independent 10,000-line chunks.
- **Robust Validation**: Detects malformed records, missing severity levels, and empty messages.
- **Detailed Aggregation**: Tracks occurrences of INFO, WARN, ERROR, and FATAL events, plus subsystem-specific hardware errors.
- **Flexible Reporting**: Outputs human-readable diagnostic summaries to the CLI and can export structured `.json` and `.txt` reports.
- **Portable & Statically Linked**: The C++ runtime is statically linked, ensuring it runs out-of-the-box on Windows machines without missing DLL errors.

---

## ðŸ’» Prerequisites (For Evaluators & Recruiters)
To build and run this project on your Windows PC, you will need:
1. **Git**
2. **CMake** (v3.16 or higher)
3. **MinGW-w64 (GCC)** (Available via MSYS2)

*(Ensure CMake and your GCC compiler `g++.exe` are added to your System PATH)*

---

## Step-by-Step Build & Run Guide

Open **PowerShell** or **VS Code Terminal** and follow these exact steps to see the project in action.

### Step 1: Clone the Repository
```powershell
git clone https://github.com/22Rupesh/MediLog-Engine.git
cd MediLog-Engine
```

### Step 2: Configure & Build the Project
We use CMake to generate the build files and compile the C++ source code into executables.

```powershell
# Create the build directory and configure CMake
cmake -B build -G "MinGW Makefiles"

# Compile the Engine and Log Generator
cmake --build build
```
*(Note: If your system uses a different generator, you can omit `-G "MinGW Makefiles"` or use Visual Studio if preferred).*

### Step 3: Generate Massive Test Data (Live Demo)
Medical devices generate huge amounts of data. Use the built-in C++ Log Generator to create a randomized, 500,000-line log file instantly:

```powershell
.\build\LogGenerator.exe 500000 .\sample_data\large_sample.log
```
*You can open `sample_data\large_sample.log` in your editor to see the generated unstructured data.*

### Step 4: Run the Engine (The Magic)
Now, process that half-a-million line file using **8 background worker threads**, and export the results to JSON and TXT formats:

```powershell
.\build\MediLogEngine.exe .\sample_data\large_sample.log 8 --json .\reports\report.json --txt .\reports\report.txt
```
*Look at the terminal output! You will see the engine parse, validate, and summarize the log file and write reports to the `reports/` folder.*

> A small sample log is included at `sample_data/sample_telemetry.log` for quick smoke runs and CI.

### Step 5: Run Automated Benchmarks (Prove Scalability)
To prove that the multithreading architecture actually improves performance, run the automated PowerShell benchmark script. It will test the engine on 1, 2, 4, and 8 threads and calculate the **Speedup** and **Throughput**.

```powershell
.\benchmarks\run_benchmarks.ps1
```
*The script will print the performance metrics to the console and save a CSV report to `reports/benchmark_results.csv`.*

---

## Project Architecture

1. **File Ingestion**: The engine streams the `.log` file rather than loading it entirely into RAM.
2. **Chunk Dispatcher**: Lines are grouped into chunks of 10,000.
3. **Async Workers**: `std::async` distributes the chunks across CPU threads. Each thread parses the line and validates the timestamp, severity, and subsystem.
4. **Thread-Safe Metrics**: Each thread calculates its own local metrics to avoid lock contention. Once a chunk is processed, it acquires a single `std::mutex` lock to merge its results into the global shared metrics object.
5. **Report Generation**: The aggregated data is exported without external JSON dependencies using a custom C++ serializer.

---
**License:** MIT License



