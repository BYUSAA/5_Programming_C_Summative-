[CmdletBinding()]
param(
    [string]$Destination = (Join-Path (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path "evidence\screenshots")
)
$ErrorActionPreference = "Stop"
$destinationPath = [System.IO.Path]::GetFullPath($Destination)
New-Item -ItemType Directory -Path $destinationPath -Force | Out-Null
Write-Host "Surface screenshot destination:" -ForegroundColor Cyan
Write-Host $destinationPath
Write-Host ""
Write-Host "To capture genuine evidence:"
Write-Host "  1. Show the real running application or Tinkercad simulation."
Write-Host "  2. Press Win + Shift + S."
Write-Host "  3. Select the application area and keep useful output visible."
Write-Host "  4. Save the capture into the destination above."
Write-Host ""
Write-Host "Do not use generated visual previews as execution evidence."
