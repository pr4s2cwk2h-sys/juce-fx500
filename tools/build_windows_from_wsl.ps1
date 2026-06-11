param(
    [string] $Source = "",
    [string] $Destination = "$env:LOCALAPPDATA\SimulEffect500\source",
    [string] $Configuration = "Release",
    [string] $Tag = ""
)

$ErrorActionPreference = "Stop"

function Resolve-NativePath {
    param(
        [Parameter(Mandatory = $true)]
        [string] $Path
    )

    return (Resolve-Path $Path).ProviderPath
}

if ([string]::IsNullOrWhiteSpace($Source)) {
    $Source = Resolve-NativePath (Join-Path $PSScriptRoot "..")
} else {
    $Source = Resolve-NativePath $Source
}

Remove-Item -Recurse -Force $Destination -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $Destination | Out-Null

robocopy $Source $Destination /MIR /R:1 /W:1 /XD .git .agents .codex build build-verify build-windows cmake-build-debug cmake-build-release .cache .vs dist package
$RobocopyExitCode = $LASTEXITCODE
if ($RobocopyExitCode -gt 7) {
    throw "robocopy failed with exit code $RobocopyExitCode"
}

Set-Location $Destination
$ReleaseScript = Join-Path $Destination "tools\build_windows_release.ps1"
if ([string]::IsNullOrWhiteSpace($Tag)) {
    & $ReleaseScript -Configuration $Configuration
} else {
    & $ReleaseScript -Configuration $Configuration -Tag $Tag
}

$BuiltDist = Join-Path $Destination "dist"
$SourceDist = Join-Path $Source "dist"
if (Test-Path $BuiltDist) {
    New-Item -ItemType Directory -Force $SourceDist | Out-Null
    Copy-Item (Join-Path $BuiltDist "*.zip") $SourceDist -Force
    Write-Host "Copied release package(s) to $SourceDist"
}
