# Automates the start of the game and drives to F2 -> Exit and Save,
# then reports the runtime dispatch misses the path produced.
#
#   title -> file select (Down+Enter to load the bottom save) -> difficulty
#   -> overworld (Enter an area) -> in-level -> F2 -> Down -> Down -> Enter
#   ("Exit and Save" is the 3rd item in the File menu).
#
# Usage:
#   .\tools\test_savequit.ps1                       # default timing
#   .\tools\test_savequit.ps1 -Keys '1=ENTER,4=DOWN,5=ENTER,...'
param(
    [string]$GameDir,
    [string]$Keys = '1=ENTER,4=DOWN,5=ENTER,9=ENTER,13=ENTER,17=SHOT,19=F2,21=DOWN,22=DOWN,23=ENTER,26=SHOT',
    [int]$MaxSeconds = 30
)

$ErrorActionPreference = 'Continue'
$repo = Split-Path -Parent $PSScriptRoot
if (-not $GameDir) { $GameDir = (Resolve-Path (Join-Path $repo '..\Empires')).Path }
$exe = Join-Path $repo 'build\Release\empires.exe'
$out = Join-Path $repo 'out\test_savequit'
New-Item -ItemType Directory -Force -Path $out | Out-Null

Write-Host "game-dir : $GameDir"
Write-Host "exe      : $exe"
Write-Host "keys     : $Keys"

Push-Location $out
Remove-Item 'misses.txt','run.log','test.wav' -ErrorAction SilentlyContinue
& $exe --headless --game-dir $GameDir --max-seconds $MaxSeconds --keys $Keys --wav test.wav > run.log 2>&1
$code = $LASTEXITCODE
Write-Host "exit code: $code"
if (Test-Path 'misses.txt') {
    Write-Host '--- dispatch misses ---'
    Get-Content 'misses.txt' | ForEach-Object { $_ }
} else {
    Write-Host '--- dispatch misses: none ---'
}
Pop-Location
