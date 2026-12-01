$ErrorActionPreference = 'Stop'

$compilerDir = 'C:\Keil_v5\ARM\ARMCLANG\bin'
$armclang = Join-Path $compilerDir 'armclang.exe'
$armasm = Join-Path $compilerDir 'armasm.exe'
$armlink = Join-Path $compilerDir 'armlink.exe'
$buildDir = Join-Path $PSScriptRoot 'build'
$demoObject = Join-Path $buildDir 'npu_demo.o'
$startupObject = Join-Path $buildDir 'startup.o'
$elfFile = Join-Path $buildDir 'npu_demo.elf'
$mapFile = Join-Path $buildDir 'npu_demo.map'

New-Item -ItemType Directory -Force -Path $buildDir | Out-Null

& $armclang --target=arm-arm-none-eabi -mcpu=cortex-m55 -mthumb -std=c11 -O0 -ffreestanding -fno-builtin -c (Join-Path $PSScriptRoot 'npu_demo.c') -o $demoObject
if ($LASTEXITCODE -ne 0) {
    throw "Arm Compiler failed with exit code $LASTEXITCODE"
}

& $armasm --cpu Cortex-M55 --thumb -o $startupObject (Join-Path $PSScriptRoot 'startup.s')
if ($LASTEXITCODE -ne 0) {
    throw "Arm assembler failed with exit code $LASTEXITCODE"
}

& $armlink $startupObject $demoObject --entry=Reset_Handler --first='startup.o(RESET)' --ro-base=0x11000000 --rw-base=0x31000000 --output=$elfFile --map --list=$mapFile
if ($LASTEXITCODE -ne 0) {
    throw "Arm linker failed with exit code $LASTEXITCODE"
}

Write-Output "Built $elfFile"
