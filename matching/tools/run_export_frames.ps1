# Track B: run ExportFrames.java on a private COPY of ghidra/project (never the shared one).
# Usage: powershell -File matching\tools\run_export_frames.ps1 [-Work <tempdir>] [-NoDecomp]
# Frames go to matching/frames/; Ghidra data facts (for data_map.py) go to <Work>\ghaux.
param([string]$Work = "$env:TEMP\windas_trackb", [switch]$NoDecomp)
$ErrorActionPreference = "Continue"
$Tools = "$env:USERPROFILE\tools"
$env:JAVA_HOME = "$Tools\jdk-21.0.13.1+2"
$env:PATH = "$env:JAVA_HOME\bin;$env:PATH"
$env:JAVA_TOOL_OPTIONS = "-Dapplication.settingsdir=$Tools\ghidra-settings"
$R = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
New-Item -ItemType Directory -Force $Work | Out-Null
if (Test-Path "$Work\gproj") { Remove-Item -Recurse -Force "$Work\gproj" }
Copy-Item "$R\ghidra\project" "$Work\gproj" -Recurse
Get-ChildItem "$Work\gproj" -Recurse -Filter "*lock*" | Remove-Item -Force
$extra = @()
if ($NoDecomp) { $extra = @("nodecomp") }
& "$Tools\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "$Work\gproj" windas `
  -process windas.exe.bak -noanalysis -readOnly `
  -scriptPath "$R\matching\tools" -postScript ExportFrames.java "$R\matching\frames" "$Work\ghaux" @extra *> "$Work\headless.log"
Select-String -Path "$Work\headless.log" -Pattern "EXPORTFRAMES:|ERROR|Exception" | Select-Object -First 20 | ForEach-Object { $_.Line }
