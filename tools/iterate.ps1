#!/usr/bin/env pwsh
# One round of the recompile loop on Windows: collect the runtime's dispatch
# misses from wherever the game was last run, merge them into work/misses.txt,
# re-lift src/recomp/gen, and rebuild.
#
#   .\tools\iterate.ps1                       # merge + relift + rebuild
#   .\tools\iterate.ps1 -Run -GameDir ..\Empires   # then play
#   .\tools\iterate.ps1 -Run -GameDir ..\Empires -Headless -Seconds 30
#
# The runtime appends each miss to misses.txt in its working directory, so this
# looks in the repository root, out\, build\Release\ and build\, and removes the
# files it consumes. It exits without rebuilding when there is nothing new.
[CmdletBinding()]
param(
    [string]$GameDir = "",
    [switch]$Run,
    [switch]$Headless,
    [string]$Keys = "",
    [int]$Seconds = 0
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
Push-Location $root
try {
    # ---- 1. collect misses -------------------------------------------------
    $sources = @('misses.txt', 'out\misses.txt', 'build\Release\misses.txt', 'build\misses.txt')
    $lines = @()
    $read = @()
    foreach ($f in $sources) {
        if (Test-Path $f) {
            $read += $f
            $lines += Get-Content $f
            Remove-Item $f -Force
        }
    }
    $before = 0
    if (Test-Path 'work\misses.txt') {
        $old = @(Get-Content 'work\misses.txt' | Where-Object { $_.Trim() })
        $before = $old.Count
        $lines += $old
    }
    $all = @($lines |
        ForEach-Object { $_.Trim() } |
        Where-Object { $_ -match '^[0-9A-Fa-f]{1,5}$' } |
        ForEach-Object { '{0:X5}' -f [Convert]::ToInt32($_, 16) } |
        Sort-Object -Unique)

    # Shared-tail labels that must never be forced: splitting them turns a loop
    # into mutual tail calls and overflows the C stack. Keep them out even when
    # the runtime keeps logging them.
    $ignore = @()
    if (Test-Path 'work\misses.ignore') {
        $ignore = @(Get-Content 'work\misses.ignore' |
            ForEach-Object { $_.Trim() } |
            Where-Object { $_ -match '^[0-9A-Fa-f]{1,5}$' } |
            ForEach-Object { '{0:X5}' -f [Convert]::ToInt32($_, 16) })
    }
    $all = @($all | Where-Object { $ignore -notcontains $_ })

    if ($read.Count -eq 0) {
        Write-Host "no new dispatch misses (work/misses.txt still lists $before)"
        if (-not $Run) { return }
    } else {
        Write-Host ("collected {0} miss file(s): {1}" -f $read.Count, ($read -join ', '))
        Set-Content 'work\misses.txt' -Value $all -Encoding ascii
        Write-Host ("work/misses.txt: {0} -> {1} entry point(s)" -f $before, $all.Count)
    }
    if ($all.Count -eq 0) {
        Write-Warning 'work/misses.txt is empty and no misses were found; nothing to lift'
        return
    }

    if ($read.Count -gt 0) {
    # ---- 2. re-lift --------------------------------------------------------
    if (-not $env:PCRECOMP_HOME) {
        $sibling = Join-Path (Split-Path -Parent $root) 'pcrecomp'
        if (Test-Path $sibling) { $env:PCRECOMP_HOME = (Resolve-Path $sibling).Path }
    }
    $python = (Get-Command python -ErrorAction SilentlyContinue).Source
    if (-not $python) { throw 'python is not on PATH' }
    Write-Host "lifting with $python ..."
    & $python -I 'tools\lift_empires.py'
    if ($LASTEXITCODE -ne 0) { throw "lift_empires.py failed ($LASTEXITCODE)" }

    # ---- 3. rebuild --------------------------------------------------------
    $cmake = (Get-Command cmake -ErrorAction SilentlyContinue).Source
    if (-not $cmake) {
        $patterns = @(
            "$env:ProgramFiles\Microsoft Visual Studio\2022\*\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe",
            "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2022\*\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
        )
        foreach ($p in $patterns) {
            $hit = Get-Item $p -ErrorAction SilentlyContinue | Select-Object -First 1
            if ($hit) { $cmake = $hit.FullName; break }
        }
    }
    if (-not $cmake) { throw 'cmake not found: run this from a Developer PowerShell, or follow the README once' }
    if (-not (Test-Path 'build\CMakeCache.txt')) {
        throw 'build/ is not configured: run the README''s cmake -S . -B build step once'
    }
    & $cmake --build 'build' --config Release --parallel
    if ($LASTEXITCODE -ne 0) { throw "build failed ($LASTEXITCODE)" }
    $exe = Get-Item 'build\Release\empires.exe' -ErrorAction SilentlyContinue
    if ($exe) { Write-Host ("built {0} ({1:N0} bytes)" -f $exe.FullName, $exe.Length) }
    }

    # ---- 4. optionally play ------------------------------------------------
    if ($Run) {
        if (-not $GameDir) { throw '-Run needs -GameDir <folder with AEPROG.EXE>' }
        if (-not (Test-Path 'out')) { New-Item -ItemType Directory 'out' | Out-Null }
        $gameArgs = @('--game-dir', (Resolve-Path $GameDir).Path)
        if ($Headless) { $gameArgs += '--headless' }
        if ($Keys) { $gameArgs += @('--keys', $Keys) }
        if ($Seconds -gt 0) { $gameArgs += @('--max-seconds', "$Seconds") }
        Write-Host ('playing: build\Release\empires.exe {0}' -f ($gameArgs -join ' '))
        Push-Location 'out'
        try { & (Join-Path $root 'build\Release\empires.exe') @gameArgs }
        finally { Pop-Location }
        Write-Host 'misses from that session are in out\misses.txt; run this again to lift them'
    }

    if (Get-Command git -ErrorAction SilentlyContinue) {
        $stat = & git diff --stat -- src/recomp/gen 2>$null
        if ($stat) { Write-Host ($stat -join "`n") }
    }
}
finally {
    Pop-Location
}
