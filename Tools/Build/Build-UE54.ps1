param(
    [string]$EngineRoot = $env:UE54_ROOT,
    [switch]$LaunchEditor
)

$ErrorActionPreference = "Stop"
$Project = Join-Path $PSScriptRoot "..\..\END_OF_WORLD.uproject"
$Project = [System.IO.Path]::GetFullPath($Project)

if (-not (Test-Path $Project)) {
    throw "Project file not found: $Project"
}

if ([string]::IsNullOrWhiteSpace($EngineRoot)) {
    $EngineRoot = "C:\Program Files\Epic Games\UE_5.4"
}

$BuildTool = Join-Path $EngineRoot "Engine\Build\BatchFiles\Build.bat"
$Editor = Join-Path $EngineRoot "Engine\Binaries\Win64\UnrealEditor.exe"

if (-not (Test-Path $BuildTool)) {
    throw "Unreal Engine 5.4 Build.bat not found. Set UE54_ROOT to the UE_5.4 installation directory. Checked: $BuildTool"
}

Write-Host "Project: $Project"
Write-Host "Engine:  $EngineRoot"
Write-Host "Building EndOfWorldEditor Win64 Development..."

& $BuildTool "EndOfWorldEditor" "Win64" "Development" "-Project=$Project" "-WaitMutex" "-NoHotReloadFromIDE"
if ($LASTEXITCODE -ne 0) {
    throw "UnrealBuildTool failed with exit code $LASTEXITCODE"
}

Write-Host "Editor target compiled successfully."

if ($LaunchEditor) {
    if (-not (Test-Path $Editor)) {
        throw "UnrealEditor.exe not found: $Editor"
    }

    Write-Host "Launching the project in Unreal Editor. This repository currently has no Content directory or authored test map, so this launch validates project/editor loading only, not gameplay."
    Start-Process -FilePath $Editor -ArgumentList @($Project, "-log")
}
