# Compile the data / config / expert / procedure-select dialog TUs (copy of pilot_build.ps1) with
# MSVC 14.44 x86 (a stand-in for VC6 until it is available).
#   powershell -File matching\tools\pilot_build_dlgdata.ps1 [-Tu SaveDataDlg,LoadDataDlg,...] [-Out <dir>]
# Objects go to matching\src\obj\<TU>.obj (derived files; delete freely).
# Flags = flags.md's VC6 line minus what MSVC 14 cannot take (/Yu, /FD), plus shims:
#   /Zc:forScope- : VC6 for-loop scoping
#   /GS- /sdl-    : no security cookies (VC6 had none; keeps frames comparable)
#   /Zc:wchar_t-  : VC6 had no native wchar_t
#   /permissive   : accept VC6-isms (binding temporaries to non-const refs, etc.)
#   /Gy-          : no function-level COMDATs (flags.md: VC6 build had no /Gy)
#   /Ob0 /Oi- /Oy-: implied by /Od on VC6; explicit here
#   /arch:IA32    : x87 float code as VC6 (as pilot_build_ui.ps1; MSVC14 defaults to SSE2)
#   /I src\ui     : "resource.h" is read from src/ui/resource.h (generated from the original's
#                   resources; the original resource.h is lost). matching\src comes first, and quoted
#                   includes search the including file's folder first, so matching headers win.
param(
    [string[]]$Tu = @('SaveDataDlg', 'LoadDataDlg', 'ConfigDlg', 'ExpertDlg', 'ProcSelDlg'),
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
