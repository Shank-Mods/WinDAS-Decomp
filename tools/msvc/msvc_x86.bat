@echo off
rem Run a command inside the 32-bit MSVC environment (x64 host -> x86 target, like the original).
rem Usage (from PowerShell): cmd /c "tools\msvc\msvc_x86.bat cl /nologo ..."
rem Git Bash mangles /switches and paths when calling cmd: use PowerShell.
rem MFC: link with /D_AFXDLL /DUNICODE /D_UNICODE ... /link /SUBSYSTEM:WINDOWS /ENTRY:wWinMainCRTStartup
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
set "VS="
for /f "usebackq delims=" %%i in (`vswhere.exe -latest -products * -requires Microsoft.VisualStudio.Component.VC.ATLMFC -property installationPath`) do set "VS=%%i"
if not defined VS (echo Visual Studio with the C++ MFC component was not found. 1>&2 & exit /b 1)
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" x64_x86 >nul || exit /b 1
%*
