<#
.SYNOPSIS
    Local build of IX-Ray 1.4 for S.T.A.L.K.E.R.: Shadow of Chernobyl (SOC).

.DESCRIPTION
    Mirrors the GitHub Actions workflow (.github/workflows/build-engine.yml):
    builds IXRay.sln for the Win32 platform with Visual Studio 2022 (v143),
    after restoring NuGet packages. This is the ONLY target built by CI -
    there are no Clear Sky / Call of Pripyat variants in this repository.

    Requirements (see .vsconfig):
      - Visual Studio 2022 with the Native Desktop workload
        (VC Tools x86.x64, ATL/MFC, Windows 10 SDK 19041)
      - nuget.exe in PATH (e.g. from Visual Studio or https://www.nuget.org/downloads)

.EXAMPLE
    .\build.ps1
    Builds the Release configuration (default).

.EXAMPLE
    .\build.ps1 -Configuration Debug
    Builds the Debug configuration.

.NOTES
    Output: bin\Win32\<Configuration>\*.exe / *.dll
    Compatible with Windows PowerShell 5.1 and PowerShell 7+.
#>
[CmdletBinding()]
param(
    [ValidateSet('Debug', 'Mixed', 'Release')]
    [string]$Configuration = 'Release',

    [ValidateSet('Win32')]
    [string]$Platform = 'Win32',

    [switch]$SkipNuGetRestore
)

$ErrorActionPreference = 'Stop'

$repoRoot = $PSScriptRoot
if ([string]::IsNullOrEmpty($repoRoot)) {
    $repoRoot = (Get-Location).Path
}
$solution = Join-Path $repoRoot 'IXRay.sln'

Write-Host "IX-Ray 1.4 for SOC (Shadow of Chernobyl)"
Write-Host "  Solution:      $solution"
Write-Host "  Configuration: $Configuration"
Write-Host "  Platform:      $Platform"

if (-not (Test-Path $solution)) {
    throw "Solution not found: $solution"
}

function Find-MSBuild {
    # Preferred: locate the newest VS 2022 install with MSBuild via vswhere.
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (Test-Path $vswhere) {
        $installPath = & $vswhere -latest -products * `
            -requires Microsoft.Component.MSBuild `
            -property installationPath 2>$null
        if ($installPath) {
            $candidate = Join-Path $installPath 'MSBuild\Current\Bin\MSBuild.exe'
            if (Test-Path $candidate) {
                return $candidate
            }
        }
    }

    # Fallback: MSBuild already in PATH (e.g. Developer PowerShell).
    $fromPath = Get-Command msbuild.exe -ErrorAction SilentlyContinue
    if ($fromPath) {
        return $fromPath.Source
    }

    # Fallback: well-known VS 2022 installation paths.
    foreach ($edition in 'Community', 'Professional', 'Enterprise', 'BuildTools') {
        $candidate = Join-Path $env:ProgramFiles "Microsoft Visual Studio\2022\$edition\MSBuild\Current\Bin\MSBuild.exe"
        if (Test-Path $candidate) {
            return $candidate
        }
    }

    throw 'MSBuild.exe not found. Install Visual Studio 2022 with the Native Desktop workload (see .vsconfig).'
}

function Find-NuGet {
    $fromPath = Get-Command nuget.exe -ErrorAction SilentlyContinue
    if ($fromPath) {
        return $fromPath.Source
    }
    $candidate = Join-Path $env:USERPROFILE '.nuget\nuget.exe'
    if (Test-Path $candidate) {
        return $candidate
    }
    throw 'nuget.exe not found in PATH. Install NuGet CLI (https://www.nuget.org/downloads) or use the copy shipped with Visual Studio.'
}

$msbuild = Find-MSBuild
Write-Host "  MSBuild:       $msbuild"

Push-Location $repoRoot
try {
    if (-not $SkipNuGetRestore) {
        $nuget = Find-NuGet
        Write-Host "  NuGet:         $nuget"
        Write-Host 'Restoring NuGet packages...'
        & $nuget restore $solution
        if ($LASTEXITCODE -ne 0) {
            throw "nuget restore failed with exit code $LASTEXITCODE"
        }
    } else {
        Write-Host 'Skipping NuGet restore (-SkipNuGetRestore).'
    }

    Write-Host "Building $Configuration|$Platform ..."
    & $msbuild $solution `
        "-p:Configuration=$Configuration" `
        "-p:Platform=$Platform" `
        -maxCpuCount `
        -nologo
    if ($LASTEXITCODE -ne 0) {
        throw "MSBuild failed with exit code $LASTEXITCODE"
    }
} finally {
    Pop-Location
}

$outputDir = Join-Path $repoRoot "bin\$Platform\$Configuration"
Write-Host ''
Write-Host "Build succeeded. Output: $outputDir"
if (Test-Path $outputDir) {
    Get-ChildItem $outputDir -File |
        Where-Object { $_.Extension -in '.exe', '.dll' } |
        ForEach-Object { Write-Host "  $($_.Name)" }
}
