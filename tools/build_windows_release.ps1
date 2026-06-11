param(
    [string] $Tag = "",
    [string] $Configuration = "Release"
)

$ErrorActionPreference = "Stop"

function Invoke-Native {
    param(
        [Parameter(Mandatory = $true)]
        [string] $FilePath,

        [string[]] $ArgumentList = @()
    )

    & $FilePath @ArgumentList
    if ($LASTEXITCODE -ne 0) {
        throw "$FilePath failed with exit code $LASTEXITCODE"
    }
}

function Assert-Command {
    param(
        [Parameter(Mandatory = $true)]
        [string] $Name
    )

    if (-not (Get-Command $Name -ErrorAction SilentlyContinue)) {
        throw "Missing required command '$Name'. Install it on Windows and make sure it is available in PATH."
    }
}

function Assert-VisualStudio2022Cpp {
    $VsWhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
    if (-not (Test-Path $VsWhere)) {
        throw "Missing vswhere.exe. Install Visual Studio 2022 or Build Tools 2022 with the Desktop development with C++ workload."
    }

    $VsPath = & $VsWhere -latest -products * -version "[17.0,18.0)" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if ([string]::IsNullOrWhiteSpace($VsPath)) {
        throw "Visual Studio 2022 C++ tools were not found. Install Visual Studio 2022 or Build Tools 2022 with the Desktop development with C++ workload."
    }

    Write-Host "Using Visual Studio 2022 at $VsPath"
}

$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$RepoRoot = (Resolve-Path (Join-Path $ScriptDir "..")).Path
$ProjectName = "SimulEffect500"
$ProductName = "Simul-Effect 500"

Assert-Command cmake
Assert-Command ctest
Assert-VisualStudio2022Cpp

if ([string]::IsNullOrWhiteSpace($Tag)) {
    $CMakeLists = Get-Content (Join-Path $RepoRoot "CMakeLists.txt") -Raw
    if ($CMakeLists -notmatch 'project\s*\(\s*SimulEffect500\s+VERSION\s+([^ \)]+)') {
        throw "Could not read project version from CMakeLists.txt; pass -Tag explicitly."
    }
    $Tag = "v$($Matches[1])"
}

$BuildDir = Join-Path $RepoRoot "build\release-windows"
$PackageDir = Join-Path $RepoRoot "package\windows"
$DistDir = Join-Path $RepoRoot "dist"
$ArtifactRoot = Join-Path $BuildDir "$($ProjectName)_artefacts\$Configuration"
$ZipPath = Join-Path $DistDir "$ProjectName-$Tag-Windows-x64.zip"

Invoke-Native cmake @("-B", $BuildDir, "-S", $RepoRoot, "-G", "Visual Studio 17 2022", "-A", "x64", "-DSE500_BUILD_TESTS=ON", "-DSE500_BUILD_STANDALONE=OFF")
Invoke-Native cmake @("--build", $BuildDir, "--config", $Configuration, "--parallel")
Invoke-Native ctest @("--test-dir", $BuildDir, "--output-on-failure", "-C", $Configuration)

$Vst3Path = Join-Path $ArtifactRoot "VST3\$ProductName.vst3"
if (-not (Test-Path $Vst3Path)) {
    throw "Missing expected VST3 artifact: $Vst3Path"
}

Remove-Item -Recurse -Force $PackageDir -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $PackageDir, $DistDir | Out-Null
Copy-Item -Recurse $Vst3Path $PackageDir
Copy-Item (Join-Path $RepoRoot "README.md") $PackageDir
Copy-Item (Join-Path $RepoRoot "docs\RESEARCH.md") $PackageDir

Remove-Item -Force $ZipPath -ErrorAction SilentlyContinue
Compress-Archive -Path (Join-Path $PackageDir "*") -DestinationPath $ZipPath -Force

Write-Host "Created $ZipPath"
