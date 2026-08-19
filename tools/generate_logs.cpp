#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <random>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: LogGenerator <num_lines> <output_file>\n";
        return 1;
    }

    int num_lines = std::stoi(argv[1]);
    std::string output_file = argv[2];

    std::vector<std::string> severities;
    for (int i = 0; i < 60; ++i) severities.push_back("INFO");
    for (int i = 0; i < 20; ++i) severities.push_back("WARN");
    for (int i = 0; i < 15; ++i) severities.push_back("ERROR");
    for (int i = 0; i < 5; ++i) severities.push_back("FATAL");

    std::vector<std::string> subsystems = {
        "MOD_ECG_SENSOR", "MOD_IMAGING_CT", "MOD_POWER_SUPPLY", "MOD_COOLING"
    };
    
    std::vector<std::string> messages = {
        "System operational.", 
        "Pressure anomalous.", 
        "Signal interference detected.", 
        "Voltage drop below threshold.", 
        "Alignment out of tolerance.",
        "Routine diagnostic passed."
    };

    std::mt19937 rng(1337);

    std::ofstream out(output_file);
    if (!out) {
        std::cerr << "Error: Failed to open " << output_file << "\n";
        return 1;
    }

    std::cout << "Generating " << num_lines << " lines to " << output_file << "...\n";

    int year = 2026, month = 8, day = 19, hour = 10, min = 0, sec = 0;

    for (int i = 0; i < num_lines; ++i) {
        const std::string& sev = severities[rng() % severities.size()];
        const std::string& sub = subsystems[rng() % subsystems.size()];
        const std::string& msg = messages[rng() % messages.size()];

        char timebuf[64];
        snprintf(timebuf, sizeof(timebuf), "%04d-%02d-%02d %02d:%02d:%02d", year, month, day, hour, min, sec);
        
        out << "[" << timebuf << "] [" << sev << "] [" << sub << "] " << msg << "\n";

        sec++;
        if (sec >= 60) { sec = 0; min++; }
        if (min >= 60) { min = 0; hour++; }
        if (hour >= 24) { hour = 0; day++; }
    }

    std::cout << "Done!\n";
    return 0;
}
