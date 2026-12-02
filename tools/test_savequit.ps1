# Run from PowerShell after building Release. Each case gets its own writable
# copy of the game and leaves its log and screenshots in out/test_savequit/.
# -Keys can override the inputs used to reach a chamber before the 30s checkpoint.
[CmdletBinding()]
param(
    [string]$GameDir = (Join-Path $PSScriptRoot '..\..\Empires'),
    [ValidateSet('ReturnToMap', 'ExitAndSave', 'StartNewGame')]
    [string[]]$Action = @('ReturnToMap', 'ExitAndSave', 'StartNewGame'),
    [string]$Keys = '1=ENTER,4=DOWN,5=ENTER,9=ENTER,13=ENTER,19=F2,21=DOWN,22=DOWN,23=ENTER,26=Y,28=ENTER',
    [ValidateRange(42, 600)][int]$MaxSeconds = 43
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$exe = (Resolve-Path (Join-Path $repo 'build\Release\empires.exe')).Path
$source = (Resolve-Path $GameDir).Path
$out = Join-Path $repo ('out\test_savequit\' + [guid]::NewGuid().ToString('N'))

# SHA-256 of small, static RGB regions in the runtime's 640x400 P6 output.
# Keep the player name, selected cavern, palette animation and cursor outside
# the checked regions. Coordinates are x, y, width, height in output pixels.
$chamber = @{ Rect = 24,366,208,28; Hash = '7c9edea86914ae8b3c5d32185f90685d159d824c71e4c2656b5eb10ade27110f' }
$cases = @{
    ReturnToMap = @{
        Downs = 2
        Title = @{ Rect = 145,45,348,24; Hash = '85d11b474c1948fa5a52f92d1f6a1d7bc817ee243a489af3bc343c0a89cdb10e' }
        Destination = @{ Rect = 225,50,185,39; Hash = '355a25bb8c37b122f6ac295665ae209f64ba4628399dbefd1eb529c174633d34' }
    }
    ExitAndSave = @{
        Downs = 4
        Title = @{ Rect = 195,67,246,21; Hash = 'afedbf6e43bf70b3b85d26db2d3a3847324db1071fc8a1ab258b7f3ad7ea84b7' }
    }
    StartNewGame = @{
        Downs = 3
        Title = @{ Rect = 192,84,254,27; Hash = 'c564f8ac01bbca53a8fdee2a2fdc709375d912c8a54e5539815abcc1f0ed9c43' }
        Destination = @{ Rect = 203,71,200,41; Hash = 'fff6387a476422a244ed00b16eb0dd5b9bac45e51c1fb3a25a5db568e1e464ef' }
    }
}

function Assert-Screen($path, $region, $description) {
    if (!(Test-Path -LiteralPath $path)) { throw "Missing $description screenshot at $path" }
    $ppm = [IO.File]::ReadAllBytes($path)
    $header = "P6`n640 400`n255`n"
    if ($ppm.Length -ne $header.Length + 640*400*3 -or
        [Text.Encoding]::ASCII.GetString($ppm, 0, $header.Length) -cne $header) {
        throw "Invalid screenshot at $path"
    }
    $x, $y, $width, $height = $region.Rect
    $rowBytes = $width * 3
    $crop = New-Object byte[] ($height * $rowBytes)
    for ($row = 0; $row -lt $height; $row++) {
        $offset = $header.Length + (($y + $row) * 640 + $x) * 3
        [Buffer]::BlockCopy($ppm, $offset, $crop, $row * $rowBytes, $rowBytes)
    }
    $sha = [Security.Cryptography.SHA256]::Create()
    try { $digest = [BitConverter]::ToString($sha.ComputeHash($crop)).Replace('-', '') }
    finally { $sha.Dispose() }
    if ($digest -ne $region.Hash) { throw "Expected $description in $path" }
}

function Assert-SaveWrites($log, $archive) {
    # Exit and Save writes the two player tables (resources 3D and 3E).
    # A successful save may rewrite identical bytes for an unchanged player.
    $afterYes = $log -split '\[keys\] inject 1579 at 38\.0', 2
    if ($afterYes.Count -ne 2) { throw 'Missing Yes key in save trace' }
    $data = [IO.File]::ReadAllBytes($archive)
    foreach ($id in 0x3D, 0x3E) {
        $begin = [BitConverter]::ToUInt32($data, 4 * $id)
        $end = [BitConverter]::ToUInt32($data, 4 * ($id + 1))
        # Each archive resource has a two-byte header ahead of its payload.
        $offset = $begin + 2
        $size = $end - $offset
        if ($size -le 0 -or $end -gt $data.Length -or
            $afterYes[1] -notmatch "(?m)^\[dos\] write [^\r\n]*AE000\.DAT offset=$offset bytes=$size\r?$") {
            throw "Missing complete save of player table $id at offset $offset ($size bytes)"
        }
    }
}

foreach ($name in $Action) {
    $case = $cases[$name]
    $dir = (New-Item -ItemType Directory -Path (Join-Path $out $name) -Force).FullName
    foreach ($file in 'AE000.DAT', 'AE001.DAT', 'AEPROG.EXE') {
        Copy-Item -LiteralPath (Join-Path $source $file) -Destination $dir
    }

    $inputs = @($Keys, '30=SHOT', '31=F2')
    $inputs += @('32.5=DOWN', '33=DOWN', '33.5=DOWN', '34=DOWN')[0..($case.Downs - 1)]
    $inputs += '36=ENTER', '37=SHOT', '38=Y', '41=SHOT'
    $argsList = '--headless', '--game-dir', '.', '--trace', '--frame-dir', '.', '--frame-every', '99999',
                '--keys', ($inputs -join ','), '--max-seconds', $MaxSeconds
    $logPath = Join-Path $dir 'run.log'
    Write-Host "Running $name in $dir"
    $proc = Start-Process $exe -ArgumentList $argsList -WorkingDirectory $dir -WindowStyle Hidden -PassThru `
        -RedirectStandardError $logPath -RedirectStandardOutput (Join-Path $dir 'stdout.log')
    try {
        # Windows PowerShell needs the process handle opened while the guest
        # is alive to read ExitCode after a timed WaitForExit.
        $null = $proc.Handle
        if (!$proc.WaitForExit(($MaxSeconds + 15) * 1000)) {
            $proc.Kill()
            $proc.WaitForExit()
            throw "$name exceeded its wall-clock deadline"
        }
        $proc.WaitForExit()
        $code = $proc.ExitCode
    } finally { $proc.Dispose() }

    $log = [IO.File]::ReadAllText($logPath)
    if (Test-Path -LiteralPath (Join-Path $dir 'misses.txt')) { throw "Dispatch miss in $dir" }
    Assert-Screen (Join-Path $dir 'shot_030.0.ppm') $chamber 'the in-level tool HUD'
    Assert-Screen (Join-Path $dir 'shot_037.0.ppm') $case.Title "$name confirmation"
    $timedOut = $log.Contains('[rt] max-seconds reached')
    if ($name -eq 'ExitAndSave') {
        if ($timedOut -or $code -ne 3) { throw "Expected guest exit code 3 for $name, got $code (timeout=$timedOut)" }
        Assert-SaveWrites $log (Join-Path $dir 'AE000.DAT')
    } else {
        if (!$timedOut -or $code -ne 0) { throw "Unexpected termination for $name (exit $code)" }
        Assert-Screen (Join-Path $dir 'shot_041.0.ppm') $case.Destination "$name destination"
    }
    Write-Host "PASS $name"
}
