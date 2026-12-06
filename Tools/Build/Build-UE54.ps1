param(
    [string]$EngineRoot = $env:UE54_ROOT,
    [switch]$LaunchEditor,
    [switch]$CreateUpgradeTestMap,
    [switch]$CreateChapterOneGrayboxMap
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
$EditorCmd = Join-Path $EngineRoot "Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
$MapScript = Join-Path $PSScriptRoot "..\Editor\Create-UpgradeMenuTestMap.py"
$ChapterOneMapScript = Join-Path $PSScriptRoot "..\Editor\Create-ChapterOneGrayboxMap.py"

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

if ($CreateUpgradeTestMap) {
    if (-not (Test-Path $EditorCmd)) {
        throw "UnrealEditor-Cmd.exe not found: $EditorCmd"
    }
    if (-not (Test-Path $MapScript)) {
        throw "Test-map generation script not found: $MapScript"
    }
    Write-Host "Generating /Game/Maps/UpgradeMenuTest using the Unreal Editor Python API..."
    & $EditorCmd $Project "-ExecutePythonScript=$MapScript" "-unattended" "-nop4" "-nosplash" "-nullrhi"
    if ($LASTEXITCODE -ne 0) {
        throw "Unreal Editor Python map generation failed with exit code $LASTEXITCODE"
    }
    Write-Host "Test-map generation command completed. Open the project and verify the saved map in the Content Browser."
}


if ($CreateChapterOneGrayboxMap) {
    if (-not (Test-Path $EditorCmd)) {
        throw "UnrealEditor-Cmd.exe not found: $EditorCmd"
    }
    if (-not (Test-Path $ChapterOneMapScript)) {
        throw "Chapter 1 map generation script not found: $ChapterOneMapScript"
    }
    Write-Host "Generating /Game/Maps/ChapterOneGraybox using the Unreal Editor Python API..."
    & $EditorCmd $Project "-ExecutePythonScript=$ChapterOneMapScript" "-unattended" "-nop4" "-nosplash" "-nullrhi"
    if ($LASTEXITCODE -ne 0) {
        throw "Chapter 1 map generation failed with exit code $LASTEXITCODE"
    }
    Write-Host "Chapter 1 graybox map generation command completed. Open the project and verify the map in the Content Browser."
}

if ($LaunchEditor) {
    if (-not (Test-Path $Editor)) {
        throw "UnrealEditor.exe not found: $Editor"
    }

    Write-Host "Launching the project in Unreal Editor. This repository currently has no Content directory or authored test map, so this launch validates project/editor loading only, not gameplay."
    Start-Process -FilePath $Editor -ArgumentList @($Project, "-log")
}
