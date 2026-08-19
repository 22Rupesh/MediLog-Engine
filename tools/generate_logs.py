import random
import sys
from datetime import datetime, timedelta

def generate_logs(num_lines, output_file):
    severities = ["INFO"] * 60 + ["WARN"] * 20 + ["ERROR"] * 15 + ["FATAL"] * 5
    subsystems = ["MOD_ECG_SENSOR", "MOD_IMAGING_CT", "MOD_POWER_SUPPLY", "MOD_COOLING"]
    messages = [
        "System operational.", 
        "Pressure anomalous.", 
        "Signal interference detected.", 
        "Voltage drop below threshold.", 
        "Alignment out of tolerance.",
        "Routine diagnostic passed."
    ]
    
    start_time = datetime(2026, 8, 19, 10, 0, 0)
    
    print(f"Generating {num_lines} lines to {output_file}...")
    
    with open(output_file, 'w') as f:
        for i in range(num_lines):
            timestamp = start_time + timedelta(seconds=i)
            sev = random.choice(severities)
            sub = random.choice(subsystems)
            msg = random.choice(messages)
            f.write(f"[{timestamp.strftime('%Y-%m-%d %H:%M:%S')}] [{sev}] [{sub}] {msg}\n")
            
    print("Done!")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python generate_logs.py <num_lines> <output_file>")
        sys.exit(1)
    
    try:
        num_lines = int(sys.argv[1])
        output_file = sys.argv[2]
        generate_logs(num_lines, output_file)
    except ValueError:
        print("Error: num_lines must be an integer.")
        sys.exit(1)
