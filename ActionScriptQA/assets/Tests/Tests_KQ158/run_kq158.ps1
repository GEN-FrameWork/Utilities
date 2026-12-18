# Run the Tests_KQ158 ActionScriptQA capture sequence (001..014) unattended.
# Requires actionscriptqa.ini [scriptrecord] outputscript=Tests_KQ158

$ErrorActionPreference = "Stop"
$asqRoot = Resolve-Path (Join-Path $PSScriptRoot "..\..\..")
$asqExe  = Join-Path $asqRoot "actionscriptqa.exe"
$ini     = Join-Path $asqRoot "assets\actionscriptqa.ini"

if (-not (Test-Path $asqExe)) { throw "Missing $asqExe" }
if (-not (Test-Path "D:\KingsQuest\kingsquest.exe")) { throw "Missing D:\KingsQuest\kingsquest.exe" }

$iniText = Get-Content $ini -Raw
if ($iniText -notmatch '(?m)^outputscript=Tests_KQ158\b') {
  Write-Warning "outputscript is not Tests_KQ158 — patching ini for this run"
  $backup = "$ini.bak_before_kq158"
  if (-not (Test-Path $backup)) { Copy-Item $ini $backup }
  $iniText = $iniText -replace '(?m)^outputscript=\S+', 'outputscript=Tests_KQ158'
  Set-Content -Path $ini -Value $iniText -NoNewline
}

Stop-Process -Name actionscriptqa, kingsquest -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 1

$env:ACTIONSCRIPTQA_AUTORUN = "f8"
$env:KINGSQUEST_RAND_SEED   = "42"
$env:KINGSQUEST_HOLD_KEY    = "1"

Write-Host "Starting ASQ AUTORUN=f8 KINGSQUEST_RAND_SEED=42 KINGSQUEST_HOLD_KEY=1"
Write-Host "Scripts: $PSScriptRoot\Tests_KQ158001.js .. 014.js"
Write-Host "This can take a long time for the full 158 route."

$p = Start-Process -FilePath $asqExe -WorkingDirectory $asqRoot -PassThru -WindowStyle Normal
Write-Host "ASQ PID $($p.Id) — leave this window open until the sequence finishes."
exit 0
