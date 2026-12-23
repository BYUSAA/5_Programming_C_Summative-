[CmdletBinding()]
param(
    [ValidateSet("check", "test", "project1", "project2", "project3", "project4", "project5")]
    [string]$Project = "check"
)

$ErrorActionPreference = "Stop"
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path

function Open-ArduinoWorkspace {
    Write-Host ""
    Write-Host "Opening the Arduino occupancy project in your Windows browser..." -ForegroundColor Cyan
    Start-Process "https://www.tinkercad.com/"
    Write-Host "Tinkercad is the platform named in the assignment. Sign in and open your saved circuit."
    Write-Host "The code-driven Wokwi project is supplementary: https://wokwi.com/projects/new/arduino-uno"
    Write-Host "Sketch: $repoRoot\Project_1_Arduino_Occupancy\src\occupancy_monitor.ino"
    Write-Host "Wokwi diagram: $repoRoot\Project_1_Arduino_Occupancy\wokwi\diagram.json"
}

function Get-UbuntuDistribution {
    if (-not (Get-Command wsl.exe -ErrorAction SilentlyContinue)) {
        throw "WSL is not installed. Run 'wsl --install -d Ubuntu' in an Administrator PowerShell window, restart Windows, then launch Ubuntu once."
    }
    $available = @(& wsl.exe --list --quiet 2>$null | ForEach-Object {
        ($_ -replace "\`0", "").Trim()
    } | Where-Object { $_ })
    if ($LASTEXITCODE -ne 0 -or $available.Count -eq 0) {
        throw "No WSL distribution is installed. Run 'wsl --install -d Ubuntu', restart Windows, and complete Ubuntu's first-run setup."
    }
    $ubuntu = $available | Where-Object { $_ -like "Ubuntu*" } | Select-Object -First 1
    if (-not $ubuntu) {
        throw "No Ubuntu WSL distribution was found. Install one with 'wsl --install -d Ubuntu'."
    }
    return $ubuntu
}

function Invoke-UbuntuCommand {
    param([Parameter(Mandatory = $true)][string]$Command)
    $distribution = Get-UbuntuDistribution
    $linuxRepo = (& wsl.exe -d $distribution -- wslpath -a -- "$repoRoot" | Out-String).Trim()
    if ($LASTEXITCODE -ne 0 -or -not $linuxRepo) {
        throw "Could not map the Windows repository path into WSL. Check that the drive is mounted in Ubuntu."
    }
    $quotedRepo = "'" + $linuxRepo.Replace("'", "'\''") + "'"
    $bashCommand = "cd $quotedRepo && $Command"
    Write-Host ""
    Write-Host "Windows Surface -> WSL distribution: $distribution" -ForegroundColor Cyan
    Write-Host "Repository: $linuxRepo"
    Write-Host "Command: $Command"
    Write-Host ""
    & wsl.exe -d $distribution -- bash -lc $bashCommand
    if ($LASTEXITCODE -ne 0) {
        throw "The WSL command failed with exit code $LASTEXITCODE."
    }
}

switch ($Project) {
    "project1" { Open-ArduinoWorkspace }
    "check" { Invoke-UbuntuCommand "make check" }
    "test" { Invoke-UbuntuCommand "make test" }
    "project2" { Invoke-UbuntuCommand "bash Project_2_Linux_Monitoring/scripts/system_monitor.sh" }
    "project3" { Invoke-UbuntuCommand "make -C Project_3_Student_Records && ./Project_3_Student_Records/build/student_records" }
    "project4" { Invoke-UbuntuCommand "make -C Project_4_Sales_Management && ./Project_4_Sales_Management/build/sales_manager" }
    "project5" { Invoke-UbuntuCommand 'make -C Project_5_Document_Analyzer && ./Project_5_Document_Analyzer/build/document_analyzer "IoT" Project_5_Document_Analyzer/input/sample/document1.txt Project_5_Document_Analyzer/input/sample/document2.txt Project_5_Document_Analyzer/input/sample/document3.txt' }
}

if ($Project -ne "project1") {
    Write-Host ""
    Write-Host "Command completed successfully." -ForegroundColor Green
}
