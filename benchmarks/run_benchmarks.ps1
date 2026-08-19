param(
    [string]$Executable = "$PSScriptRoot\..\build\MediLogEngine.exe",
    [string]$Generator = "$PSScriptRoot\..\build\LogGenerator.exe",
    [string]$LogFile = "$PSScriptRoot\..\sample_data\large_sample.log",
    [int]$Lines = 500000
)

# Check if log file exists, if not generate it
if (-not (Test-Path $LogFile)) {
    Write-Host "Log file not found. Generating $Lines lines..."
    & $Generator $Lines $LogFile
}

$workers = @(1, 2, 4, 8)
$results = @()
$baselineTime = 0

Write-Host "Starting Benchmarks..."
Write-Host "Dataset: $Lines lines"
Write-Host "Executable: $Executable"
Write-Host "----------------------------------------"

foreach ($w in $workers) {
    Write-Host "Running with $w workers..." -NoNewline
    
    # We run the executable and capture its output
    $output = & $Executable $LogFile $w
    
    # Parse the processing time from the output
    $timeLine = $output | Where-Object { $_ -match "Processing Time\s*:\s*(\d+)" }
    
    if ($timeLine -match "Processing Time\s*:\s*(\d+)") {
        $timeMs = [int]$matches[1]
        
        if ($w -eq 1) {
            $baselineTime = $timeMs
        }
        
        $speedup = 0
        if ($timeMs -gt 0) {
            $speedup = [math]::Round($baselineTime / $timeMs, 2)
        }
        
        $throughput = 0
        if ($timeMs -gt 0) {
            $throughput = [math]::Round(($Lines / ($timeMs / 1000)), 0)
        }
        
        Write-Host " ${timeMs}ms (Speedup: ${speedup}x, Throughput: ${throughput} lines/sec)"
        
        $results += [PSCustomObject]@{
            Dataset = $Lines
            Workers = $w
            TimeMs = $timeMs
            Throughput = $throughput
            Speedup = $speedup
        }
    } else {
        Write-Host " Failed to parse time!"
    }
}

$csvPath = "$PSScriptRoot\..\reports\benchmark_results.csv"
$results | Export-Csv -Path $csvPath -NoTypeInformation
Write-Host "----------------------------------------"
Write-Host "Benchmark complete. Results saved to $csvPath"
