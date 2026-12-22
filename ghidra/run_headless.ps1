# Re-import windas.exe.bak, run auto-analysis, export decomp/raw + reports.
# Uses its own Ghidra settings dir: the default one on this machine has a stale
# OSGi (felix) cache from an earlier Ghidra run that crashes script loading.
$ErrorActionPreference = "Continue"
$Tools = "$env:USERPROFILE\tools"
$env:JAVA_HOME = "$Tools\jdk-21.0.13.1+2"
$env:PATH = "$env:JAVA_HOME\bin;$env:PATH"
$env:JAVA_TOOL_OPTIONS = "-Dapplication.settingsdir=$Tools\ghidra-settings"
$R = Split-Path -Parent $PSScriptRoot
# Regenerate ghidra/names.tsv from NAMES.md first
python -I "$R\tools\resolve_names.py"
& "$Tools\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "$R\ghidra\project" windas `
  -import "$R\original\windas\windas.exe.bak" -overwrite `
  -scriptPath "$R\ghidra\scripts" -postScript ApplyNames.java "$R" -postScript ExportAll.java "$R" *> "$R\ghidra\headless.log"
Select-String -Path "$R\ghidra\headless.log" -Pattern "APPLYNAMES:|ApplyNames: failed|EXPORT:|ERROR" | ForEach-Object { $_.Line }
