#Requires -Version 5.1
<#
.SYNOPSIS
    One-shot Release build, single-file packaging and acceptance gate for JKPS-Mod.

.DESCRIPTION
    A. Configure + build with the Release static recipe (MinGW Makefiles by default).
    B. Copy the freshly built exe to dist\<TargetName> (JKPS.cfg is never touched).
    C. Compress with UPX when available; skip with a notice when it is not.
    D. Gate: size budget + PE import table must contain system DLLs only.

    Size budget: 1200 KiB when UPX compression succeeded, 2600 KiB otherwise.
    Non-system DLLs (libstdc++ / libgcc / libwinpthread / sfml- / VCRUNTIME / MSVCP)
    fail the gate.

.PARAMETER TargetName
    File name of the published artifact inside dist\. Default: JKPS.exe.
    The CMake target stays JKPS-Mod, so the built exe is renamed on copy.

.PARAMETER SfmlDir
    Optional CMAKE_PREFIX_PATH pointing at a static SFML installation.
    Falls back to $env:SFML_DIR when omitted.

.PARAMETER SkipUpx
    Never compress, even when upx.exe is on PATH.

.PARAMETER VerifyOnly
    Skip build/copy/compress and only run the gate against the existing dist artifact.

.PARAMETER Dev
    Fast iteration: skip cmake configure (when a cache exists), stop after the
    build and leave dist/ untouched. Use the plain invocation to publish.

.EXAMPLE
    ./Headers/build_release.ps1 -SfmlDir C:/dev/sfml-static

.EXAMPLE
    ./Headers/build_release.ps1 -VerifyOnly

.EXAMPLE
    ./Headers/build_release.ps1 -Dev
#>
[CmdletBinding()]
param(
    [string]$TargetName = 'JKPS.exe',
    [string]$SfmlDir = $env:SFML_DIR,
    [switch]$SkipUpx,
    [switch]$VerifyOnly,
    [switch]$Dev
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$Root = Split-Path -Parent $PSScriptRoot
$BuildDir = Join-Path $Root 'build'
$DistDir = Join-Path $Root 'dist'
$ProjectName = 'JKPS-Mod'
$DistExe = Join-Path $DistDir $TargetName

$UpKiB = 1200
$NoUpKiB = 2600
$Forbidden = @('libstdc++', 'libgcc', 'libwinpthread', 'sfml-', 'VCRUNTIME', 'MSVCP')

function Write-Step([string]$Text) {
    Write-Host ''
    Write-Host "==> $Text" -ForegroundColor Cyan
}

function Convert-RvaToOffset {
    param(
        [Parameter(Mandatory)]$Sections,
        [Parameter(Mandatory)][uint32]$Rva
    )
    foreach ($s in $Sections) {
        $span = [Math]::Max($s.VSize, $s.RawSize)
        if ($Rva -ge $s.VAddr -and $Rva -lt ($s.VAddr + $span)) {
            return [uint32]($s.RawPtr + ($Rva - $s.VAddr))
        }
    }
    return $null
}

function Get-PeImports {
    param([Parameter(Mandatory)][string]$Path)

    $bytes = [System.IO.File]::ReadAllBytes($Path)
    if ($bytes.Length -lt 64) { throw 'File too small to be a PE image.' }

    $peOffset = [BitConverter]::ToInt32($bytes, 0x3C)
    if ($bytes[$peOffset] -ne 0x50 -or $bytes[$peOffset + 1] -ne 0x45) {
        throw 'Not a PE image (missing PE signature).'
    }

    $sectionCount = [BitConverter]::ToUInt16($bytes, $peOffset + 6)
    $optSize = [BitConverter]::ToUInt16($bytes, $peOffset + 20)
    $opt = $peOffset + 24

    $magic = [BitConverter]::ToUInt16($bytes, $opt)
    if ($magic -eq 0x20B) { $dirBase = $opt + 112 }
    elseif ($magic -eq 0x10B) { $dirBase = $opt + 96 }
    else { throw ("Unknown PE optional header magic 0x{0:X4}." -f $magic) }

    $sections = New-Object System.Collections.Generic.List[object]
    $secBase = $opt + $optSize
    for ($i = 0; $i -lt $sectionCount; $i++) {
        $o = $secBase + $i * 40
        $name = [System.Text.Encoding]::ASCII.GetString($bytes, $o, 8).TrimEnd([char]0)
        $sections.Add([pscustomobject]@{
            Name    = $name
            VSize   = [BitConverter]::ToUInt32($bytes, $o + 8)
            VAddr   = [BitConverter]::ToUInt32($bytes, $o + 12)
            RawSize = [BitConverter]::ToUInt32($bytes, $o + 16)
            RawPtr  = [BitConverter]::ToUInt32($bytes, $o + 20)
        })
    }

    $importRva = [BitConverter]::ToUInt32($bytes, $dirBase + 8)
    if ($importRva -eq 0) {
        return [pscustomobject]@{ Dlls = @(); Sections = $sections.ToArray() }
    }

    $dlls = New-Object System.Collections.Generic.List[string]
    $cursor = Convert-RvaToOffset -Sections $sections -Rva $importRva
    while ($null -ne $cursor) {
        $nameRva = [BitConverter]::ToUInt32($bytes, [int]$cursor + 12)
        if ($nameRva -eq 0) { break }
        $nameOff = Convert-RvaToOffset -Sections $sections -Rva $nameRva
        if ($null -eq $nameOff) { break }
        $end = [int]$nameOff
        while ($end -lt $bytes.Length -and $bytes[$end] -ne 0) { $end++ }
        $dlls.Add([System.Text.Encoding]::ASCII.GetString($bytes, [int]$nameOff, $end - [int]$nameOff))
        $cursor += 20
    }

    return [pscustomobject]@{ Dlls = $dlls.ToArray(); Sections = $sections.ToArray() }
}

function Invoke-Gate {
    param([Parameter(Mandatory)][string]$Path, [bool]$Compressed)

    $limitKiB = if ($Compressed) { $UpKiB } else { $NoUpKiB }
    $sizeBytes = (Get-Item -LiteralPath $Path).Length
    $sizeKiB = [Math]::Round($sizeBytes / 1KB, 1)

    Write-Step ("Gate: size budget ({0} KiB limit, {1})" -f $limitKiB, $(if ($Compressed) { 'UPX compressed' } else { 'not compressed' }))
    Write-Host ("    {0:N0} bytes = {1} KiB" -f $sizeBytes, $sizeKiB)
    if ($sizeKiB -gt $limitKiB) {
        throw ("Size gate failed: {0} KiB exceeds the {1} KiB budget." -f $sizeKiB, $limitKiB)
    }

    Write-Step 'Gate: PE import table (system DLLs only)'
    $pe = Get-PeImports -Path $Path
    if ($pe.Dlls.Count -eq 0) { throw 'Import gate failed: no imported DLLs could be parsed.' }

    foreach ($dll in ($pe.Dlls | Sort-Object -Unique)) {
        Write-Host "    $dll"
    }
    $violations = @($pe.Dlls | Where-Object {
            $name = $_
            @($Forbidden | Where-Object { $name -match [regex]::Escape($_) }).Count -gt 0
        } | Sort-Object -Unique)
    if ($violations.Count -gt 0) {
        throw ("Import gate failed: non-system DLL(s) found -> {0}" -f ($violations -join ', '))
    }

    $hash = (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash
    $sections = ($pe.Sections | ForEach-Object { $_.Name }) -join ' / '

    Write-Step 'Result'
    Write-Host ("    artifact : {0}" -f $Path)
    Write-Host ("    size     : {0} KiB ({1:N0} bytes)" -f $sizeKiB, $sizeBytes)
    Write-Host ("    sha256   : {0}" -f $hash)
    Write-Host ("    dlls     : {0} (all system libraries)" -f ($pe.Dlls | Sort-Object -Unique).Count)
    Write-Host ("    sections : {0}" -f $sections)
    Write-Host ("    gate     : PASS (limit {0} KiB)" -f $limitKiB) -ForegroundColor Green
}

$total = [System.Diagnostics.Stopwatch]::StartNew()
$compressed = $false

try {
    if ($VerifyOnly) {
        if (-not (Test-Path -LiteralPath $DistExe)) {
            throw ("Nothing to verify: {0} does not exist." -f $DistExe)
        }
        $packed = (Get-PeImports -Path $DistExe).Sections | Where-Object { $_.Name -like 'UPX*' }
        $compressed = [bool]$packed
        Write-Host ("Verifying existing artifact (UPX: {0})" -f $compressed) -ForegroundColor Yellow
        $total.Stop()
        Invoke-Gate -Path $DistExe -Compressed $compressed
        Write-Host ("    elapsed  : {0:N1} s" -f $total.Elapsed.TotalSeconds)
        return
    }

    # --- A. configure + build ------------------------------------------------
    $cmake = Get-Command cmake -ErrorAction SilentlyContinue
    if (-not $cmake) {
        throw 'cmake was not found on PATH. Install CMake (>= 3.16) and a MinGW-w64 toolchain, then reopen the shell.'
    }

    $hasCache = Test-Path -LiteralPath (Join-Path $BuildDir 'CMakeCache.txt')
    if ($Dev -and $hasCache) {
        Write-Step 'A. Configure (skipped, -Dev reuses build/CMakeCache.txt)'
    }
    else {
        Write-Step 'A. Configure (Release, static)'
        $configure = @('-S', $Root, '-B', $BuildDir, '-DCMAKE_BUILD_TYPE=Release')
        if (-not $hasCache) {
            # First configure in a clean tree: pin the generator the project is tested with.
            $configure += @('-G', 'MinGW Makefiles')
        }
        if ($SfmlDir) { $configure += "-DCMAKE_PREFIX_PATH=$SfmlDir" }
        Write-Host ("    cmake {0}" -f ($configure -join ' '))
        & cmake @configure
        if ($LASTEXITCODE -ne 0) { throw "cmake configure failed with exit code $LASTEXITCODE." }
    }

    Write-Step 'A. Build'
    & cmake --build $BuildDir --parallel
    if ($LASTEXITCODE -ne 0) { throw "cmake build failed with exit code $LASTEXITCODE." }

    $builtExe = Join-Path $BuildDir "$ProjectName.exe"
    if (-not (Test-Path -LiteralPath $builtExe)) {
        $candidate = Get-ChildItem -LiteralPath $BuildDir -Filter '*.exe' -File |
            Where-Object { $_.Name -notmatch '^cmake' } | Sort-Object LastWriteTime -Descending | Select-Object -First 1
        if (-not $candidate) { throw ("Build produced no executable under {0}." -f $BuildDir) }
        $builtExe = $candidate.FullName
    }
    Write-Host ("    built: {0}" -f $builtExe)

    if ($Dev) {
        $total.Stop()
        Write-Step 'Result (-Dev: build only, dist/ untouched)'
        Write-Host ("    exe      : {0}" -f $builtExe)
        Write-Host ("    size     : {0} KiB" -f [Math]::Round((Get-Item -LiteralPath $builtExe).Length / 1KB, 1))
        Write-Host ("    elapsed  : {0:N1} s" -f $total.Elapsed.TotalSeconds)
        Write-Host '    run it directly to test; use ./Headers/build_release.ps1 (without -Dev) to publish.' -ForegroundColor Yellow
        exit 0
    }

    # --- B. publish into dist\ ----------------------------------------------
    Write-Step ("B. Copy to dist\{0}" -f $TargetName)
    if (-not (Test-Path -LiteralPath $DistDir)) {
        New-Item -ItemType Directory -Path $DistDir | Out-Null
    }
    if (Test-Path -LiteralPath $DistExe) {
        Write-Host '    note: an existing artifact is being replaced; JKPS.cfg is left untouched.' -ForegroundColor Yellow
    }
    Copy-Item -LiteralPath $builtExe -Destination $DistExe -Force
    Write-Host ("    published: {0}" -f $DistExe)

    # --- C. optional UPX ----------------------------------------------------
    Write-Step 'C. Compress (UPX)'
    $upx = Get-Command upx -ErrorAction SilentlyContinue
    if ($SkipUpx) {
        Write-Host '    skipped: -SkipUpx was specified.' -ForegroundColor Yellow
    }
    elseif (-not $upx) {
        Write-Host '    skipped: upx was not found on PATH; shipping the natively trimmed exe.' -ForegroundColor Yellow
        Write-Host ("    budget switches to {0} KiB." -f $NoUpKiB)
    }
    else {
        & upx --best --lzma $DistExe
        if ($LASTEXITCODE -eq 0) {
            $compressed = $true
        }
        else {
            Write-Host '    --lzma failed; retrying with --best.' -ForegroundColor Yellow
            & upx --best $DistExe
            $compressed = ($LASTEXITCODE -eq 0)
            if (-not $compressed) { Write-Host '    upx failed; keeping the uncompressed exe.' -ForegroundColor Yellow }
        }
    }

    # --- D. gates -----------------------------------------------------------
    $total.Stop()
    Invoke-Gate -Path $DistExe -Compressed $compressed
    Write-Host ("    elapsed  : {0:N1} s" -f $total.Elapsed.TotalSeconds)
    exit 0
}
catch {
    if ($total.IsRunning) { $total.Stop() }
    Write-Host ''
    Write-Host ('FAILED: {0}' -f $_.Exception.Message) -ForegroundColor Red
    exit 1
}
