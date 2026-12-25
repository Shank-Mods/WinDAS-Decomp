<#
  Tests of the MFC windows in src/ui. Build the program first (src\ui\build.ps1): this links its objects.
      powershell -ExecutionPolicy Bypass -File tests\ui\run.ps1
#>
param([string]$StepDlgObj)      # another StepDlg object to test, instead of the built one
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
Set-Location $root
$obj = Join-Path $root 'build\ui\obj'
$out = Join-Path $root 'build\ui\test'
New-Item -ItemType Directory -Force $out | Out-Null
$bat = Join-Path $root 'tools\msvc\msvc_x86.bat'
$exe = Join-Path $out 'test_ui.exe'
$flags = '/nologo /c /std:c++17 /EHsc /W3 /MD /O2 /permissive- /Zc:__cplusplus /DWIN32 /D_WINDOWS /DNDEBUG /D_MBCS /D_AFXDLL /DNO_WARN_MBCS_MFC_DEPRECATION /D_WIN32_WINNT=0x0601 /D_CRT_SECURE_NO_WARNINGS /Isrc\core /Isrc\ui /Itests\common'
& cmd /c "`"$bat`" cl $flags /Fo`"$out\test_step_buttons.obj`" tests\ui\test_step_buttons.cpp 2>&1"
if ($LASTEXITCODE -ne 0) { throw 'compile failed' }
$objs = @(Get-ChildItem "$obj\*.obj" | ForEach-Object { $_.FullName })
if ($StepDlgObj) { $objs = @($objs | Where-Object { $_ -notlike '*\ui_StepDlg.obj' }) + (Resolve-Path $StepDlgObj).Path }
$list = (($objs + "$out\test_step_buttons.obj" + "$obj\windas.res") | ForEach-Object { "`"$_`"" }) -join ' '
Set-Content -Encoding ascii "$out\link.rsp" "/nologo /MACHINE:X86 /SUBSYSTEM:CONSOLE /ENTRY:mainCRTStartup /OUT:`"$exe`" $list"
& cmd /c "`"$bat`" link @`"$out\link.rsp`" 2>&1"
if ($LASTEXITCODE -ne 0) { throw 'link failed' }
& $exe
exit $LASTEXITCODE
