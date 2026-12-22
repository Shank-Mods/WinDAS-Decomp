# Delink windas.exe into per-function (or per-TU) COFF objects with ghidra-delinker-extension.
# Never touches ghidra/project: it copies it to a temp dir first.
#   powershell -File matching\tools\ghidra\run_delink.ps1 -List <listfile> -Out <outdir>
# listfile: written by `python -I matching\tools\make_targets.py --delink-list <file> [--by-tu]`.
# Requires the extension unzipped in $env:USERPROFILE\tools\ghidra-settings\ghidra\ghidra_12.2_PUBLIC\Extensions.
param([Parameter(Mandatory=$true)][string]$List, [Parameter(Mandatory=$true)][string]$Out, [string]$Synth = "all", [string]$DebugSym = "")
$ErrorActionPreference = "Continue"
$Tools = "$env:USERPROFILE\tools"
$env:JAVA_HOME = "$Tools\jdk-21.0.13.1+2"
$env:PATH = "$env:JAVA_HOME\bin;$env:PATH"
$env:JAVA_TOOL_OPTIONS = "-Dapplication.settingsdir=$Tools\ghidra-settings"
$R = Resolve-Path "$PSScriptRoot\..\..\.."
$Tmp = Join-Path $env:TEMP ("windas_delink_" + [guid]::NewGuid().ToString("N").Substring(0, 8))
New-Item -ItemType Directory -Force $Tmp | Out-Null
Copy-Item -Recurse -Force "$R\ghidra\project\*" $Tmp
New-Item -ItemType Directory -Force $Out | Out-Null
& "$Tools\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" $Tmp windas -process windas.exe.bak -noanalysis `
  -scriptPath "$PSScriptRoot" -postScript DelinkWindas.java $Out $List $Synth $DebugSym *> "$Out\delink.log"
Select-String -Path "$Out\delink.log" -Pattern "DELINK:|ERROR|Exception" | Select-Object -First 40 | ForEach-Object { $_.Line }
Remove-Item -Recurse -Force $Tmp
