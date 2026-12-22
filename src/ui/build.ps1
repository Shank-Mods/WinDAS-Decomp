<#
  Build the WinDAS rebuild MFC shell (32-bit, MSVC 14.44, MFC as a DLL, MBCS).

  Usage (from the repo root, in PowerShell):
      powershell -ExecutionPolicy Bypass -File src\ui\build.ps1            # incremental
      powershell -ExecutionPolicy Bypass -File src\ui\build.ps1 -Clean     # rebuild everything
      powershell -ExecutionPolicy Bypass -File src\ui\build.ps1 -Rc        # regenerate windas.rc first

  Output: build\ui\windas_rebuild.exe (objects in build\ui\obj).
  Compiles src/core/{common,ecs,data,sg,prc,app,dlgpreset,dlgdata} and src/ui at /W3. Warnings from src/ui fail the build.
  Every compiler call goes through tools\msvc\msvc_x86.bat (vcvarsall x64_x86).
#>
param([switch]$Clean, [switch]$Rc)

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
Set-Location $root
$out = Join-Path $root 'build\ui'
$obj = Join-Path $out 'obj'
if ($Clean -and (Test-Path $out)) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $obj | Out-Null

if ($Rc -or -not (Test-Path 'src\ui\windas.rc') -or -not (Test-Path 'src\ui\res\bitmap134.bmp')) {
    $exe = 'original\windas\windas.exe.bak'; if (-not (Test-Path $exe)) { $exe = 'original\windas\windas.exe' }
    if (-not (Test-Path $exe)) { throw 'Put your windas.exe in original\windas first (see BUILDING.md)' }
    & python -I tools\make_rc.py $exe src\ui
    if ($LASTEXITCODE -ne 0) { throw 'make_rc.py failed' }
}

$bat = Join-Path $root 'tools\msvc\msvc_x86.bat'
# Core layers the shell links. app holds CWINDASDoc/CWINDASApp logic, MonitorEnterService etc.;
# dlgpreset and dlgdata hold the dialog logic the MFC shells (PresetDlgs.cpp, DataDlgs.cpp) wrap.
$coreAreas = @('common', 'ecs', 'data', 'sg', 'prc', 'app', 'dlgpreset', 'dlgdata')

$defsCommon = '/DWIN32 /D_WINDOWS /DNDEBUG /D_MBCS /D_AFXDLL /DNO_WARN_MBCS_MFC_DEPRECATION /D_WIN32_WINNT=0x0601 /D_CRT_SECURE_NO_WARNINGS'
$cflags = "/nologo /c /std:c++17 /EHsc /W3 /MD /O2 /Zi /GS /permissive- /Zc:__cplusplus $defsCommon /Isrc\core"
$uiflags = "$cflags /Isrc\ui"

function Invoke-Msvc([string]$cmdline) {
    $full = "`"$bat`" $cmdline"
    $text = & cmd /c "$full 2>&1"
    return @{ Code = $LASTEXITCODE; Text = ($text -join "`n") }
}

function Needs-Build([string]$src, [string]$objFile, [string[]]$deps) {
    if (-not (Test-Path $objFile)) { return $true }
    $t = (Get-Item $objFile).LastWriteTimeUtc
    if ((Get-Item $src).LastWriteTimeUtc -gt $t) { return $true }
    foreach ($d in $deps) { if ((Get-Item $d).LastWriteTimeUtc -gt $t) { return $true } }
    return $false
}

$allHeaders = @(Get-ChildItem -Recurse -Include *.h src\core, src\ui | ForEach-Object { $_.FullName })
$objs = @()
$uiWarnings = 0
$failed = $false

$units = @()
foreach ($a in $coreAreas) {
    Get-ChildItem "src\core\$a\*.cpp" | ForEach-Object { $units += @{ Src = $_.FullName; Obj = (Join-Path $obj "core_$($a)_$($_.BaseName).obj"); Ui = $false } }
}
Get-ChildItem 'src\ui\*.cpp' | ForEach-Object { $units += @{ Src = $_.FullName; Obj = (Join-Path $obj "ui_$($_.BaseName).obj"); Ui = $true } }

foreach ($u in $units) {
    $objs += $u.Obj
    if (-not (Needs-Build $u.Src $u.Obj $allHeaders)) { continue }
    $flags = if ($u.Ui) { $uiflags } else { $cflags }
    $r = Invoke-Msvc "cl $flags /Fd`"$obj\vc.pdb`" /Fo`"$($u.Obj)`" `"$($u.Src)`""
    $lines = $r.Text -split "`n" | Where-Object { $_ -match 'warning|error' }
    foreach ($l in $lines) { Write-Host $l }
    if ($u.Ui) { $uiWarnings += @($lines | Where-Object { $_ -match 'src\\ui\\.*warning' }).Count }
    if ($r.Code -ne 0) { $failed = $true; if (Test-Path $u.Obj) { Remove-Item $u.Obj } }
}
if ($failed) { throw 'compile failed' }

# Resources
$res = Join-Path $obj 'windas.res'
if (Needs-Build 'src\ui\windas.rc' $res @((Get-ChildItem src\ui\res\* | ForEach-Object { $_.FullName }) + 'src\ui\resource.h')) {
    $r = Invoke-Msvc "rc /nologo $defsCommon /Isrc\ui /fo`"$res`" src\ui\windas.rc"
    if ($r.Text) { Write-Host $r.Text }
    if ($r.Code -ne 0) { throw 'rc failed' }
}

$exe = Join-Path $out 'windas_rebuild.exe'
$objList = ($objs | ForEach-Object { "`"$_`"" }) -join ' '
$rsp = Join-Path $obj 'link.rsp'
Set-Content -Encoding ascii $rsp "/nologo /DEBUG /OPT:REF /MACHINE:X86 /SUBSYSTEM:WINDOWS /ENTRY:WinMainCRTStartup /OUT:`"$exe`" $objList `"$res`""
$r = Invoke-Msvc "link @`"$rsp`""
if ($r.Text) { Write-Host $r.Text }
if ($r.Code -ne 0) { throw 'link failed' }
if ($uiWarnings -gt 0) { throw "$uiWarnings warning(s) from src\ui" }
Write-Host "OK: $exe"
