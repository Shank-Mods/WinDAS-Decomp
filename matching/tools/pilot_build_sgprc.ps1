# Compile the SG + ProcStepDlg matching TUs (copy of pilot_build.ps1) with MSVC 14.44 x86.
#   powershell -File matching\tools\pilot_build_sgprc.ps1 [-Tu SgMode,VgVtg,QdSg,SgCtrl,AstroSg,ProcStepDlg] [-Out <dir>]
# Objects go to matching\src\obj\<TU>.obj (derived files; delete freely).
#   /arch:IA32    : (added for the SG/ProcStepDlg TUs) x87 float code as VC6; MSVC14 defaults to SSE2
# Flags = flags.md's VC6 line minus what MSVC 14 cannot take (/Yu, /FD), plus shims:
#   /Zc:forScope- : VC6 for-loop scoping (not needed by the pilot sources, kept for later TUs)
#   /GS- /sdl-    : no security cookies (VC6 had none; keeps frames comparable)
#   /Zc:wchar_t-  : VC6 had no native wchar_t
#   /permissive   : accept VC6-isms (binding temporaries to non-const refs, etc.)
#   /Gy-          : no function-level COMDATs (flags.md: VC6 build had no /Gy)
#   /Ob0 /Oi- /Oy-: implied by /Od on VC6; explicit here
#   /I src\ui     : (added by the header integration) "resource.h" only: ProcStepDlg.cpp and SgMode.cpp
#                   now include the real dialog headers (FactPresetDlg.h, ControlSgDlg.h, ...).
#                   matching\src comes first, so the matching headers win over src/ui's portable ones.
param(
    [string[]]$Tu = @('SgMode', 'VgVtg', 'QdSg', 'SgCtrl', 'AstroSg', 'ProcStepDlg'),
    [string]$Out = ''
)
$R = Resolve-Path (Join-Path $PSScriptRoot '..\..')
$src = Join-Path $R 'matching\src'
$ui = Join-Path $R 'src\ui'
if (-not $Out) { $Out = Join-Path $src 'obj' }
New-Item -ItemType Directory -Force $Out | Out-Null
$bat = Join-Path $R 'tools\msvc\msvc_x86.bat'
$flags = '/nologo /c /MD /W3 /GX /Od /arch:IA32 /Ob0 /Oi- /Oy- /Gy- /GS- /sdl- /Zc:wchar_t- /Zc:forScope- /permissive /D WIN32 /D NDEBUG /D _WINDOWS /D _AFXDLL /D _MBCS'
$ok = $true
foreach ($t in $Tu) {
    $cpp = Join-Path $src "$t.cpp"
    $obj = Join-Path $Out "$t.obj"
    Write-Output "=== $t"
    cmd /c "`"$bat`" cl $flags /I`"$src`" /I`"$ui`" /Fo`"$obj`" `"$cpp`""
    if ($LASTEXITCODE -ne 0) { $ok = $false; Write-Output "FAILED: $t" }
}
if (-not $ok) { exit 1 }
