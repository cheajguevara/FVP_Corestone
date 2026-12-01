# Corstone SSE-320 Ethos-U85 NPU 2-Layer CNN Demo

This bare-metal example runs a quantized INT8 2-layer Convolutional Neural Network (`Conv2D 3x3 + ReLU -> Conv2D 1x1 + ReLU`) on the **Arm Ethos-U85 (256 MACs/cycle)** NPU in `FVP_Corstone_SSE-320.exe`.

## Files
- `startup.s` — Cortex-M vector table (`0x30004000` MSP, `Reset_Handler`)
- `cnn_model.h` — Regor/Vela 5.3.0 compiled Ethos-U85 command stream (960 bytes after the 32-byte `COP1` header), compressed weights (`608` bytes), and tensor arena metadata (`256` bytes)
- `npu_demo.c` — Bare-metal Ethos-U85 driver (`0x50004000`) configuring `BASEP0`/`BASEP1`, `QBASE`/`QSIZE`, launching the NPU, and verifying completion via `NPU_REG_STATUS` and `NPU_REG_QREAD`
- `build.ps1` / `run.ps1` — Build and headless FVP run scripts

## Build & Run
```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
powershell -ExecutionPolicy Bypass -File .\run.ps1
```
