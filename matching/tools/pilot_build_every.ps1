# Run every pilot_build*.ps1 script (all 53 TUs, each with its own pilot flags) into one obj
# folder, for shape_snapshot.py. Integration helper.
#   powershell -File matching\tools\pilot_build_every.ps1 [-Out <dir>]
param([string]$Out = '')
$scripts = @('pilot_build.ps1', 'pilot_build_data.ps1', 'pilot_build_dlgdata.ps1', 'pilot_build_misc.ps1',
             'pilot_build_preset.ps1', 'pilot_build_sgprc.ps1', 'pilot_build_ui.ps1')
$fail = @()
foreach ($s in $scripts) {
    $p = Join-Path $PSScriptRoot $s
    if ($Out) { $o = & powershell -NoProfile -ExecutionPolicy Bypass -File $p -Out $Out 2>&1 | ForEach-Object { "$_" } }
    else      { $o = & powershell -NoProfile -ExecutionPolicy Bypass -File $p 2>&1 | ForEach-Object { "$_" } }
    $o | Where-Object { $_ -match '^FAILED|error C|fatal error' } | ForEach-Object { $fail += "$s : $_" }
    Write-Output "$s exit $LASTEXITCODE"
}
$fail | Select-Object -First 60
