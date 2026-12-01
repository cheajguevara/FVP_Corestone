$ErrorActionPreference = 'Stop'

$fvpDir = 'C:\Program Files\Arm\FVP_Corstone_SSE-320'
$model = Join-Path $fvpDir 'models\Win64_VC2019\FVP_Corstone_SSE-320.exe'
$elfFile = Join-Path $PSScriptRoot 'build\npu_demo.elf'

if (!(Test-Path $model)) {
    throw "Corstone SSE-320 FVP was not found at $model"
}
if (!(Test-Path $elfFile)) {
    throw "Built ELF not found at $elfFile. Run .\build.ps1 first."
}

$env:PATH = "$fvpDir\python;$fvpDir\models\Win64_VC2019;$env:PATH"
$env:PYTHONHOME = "$fvpDir\python"

& $model `
    --parameter mps4_board.subsystem.cpu0.semihosting-enable=1 `
    --parameter mps4_board.visualisation.disable-visualisation=1 `
    --parameter vis_hdlcd.disable_visualisation=1 `
    --parameter mps4_board.telnetterminal0.start_telnet=0 `
    --parameter mps4_board.telnetterminal1.start_telnet=0 `
    --parameter mps4_board.telnetterminal2.start_telnet=0 `
    --parameter mps4_board.telnetterminal5.start_telnet=0 `
    --application $elfFile `
    --cyclelimit 500000

if ($LASTEXITCODE -ne 0) {
    throw "FVP exited with code $LASTEXITCODE"
}
