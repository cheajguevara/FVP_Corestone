阿杰·库马尔·达什与吉特哈布代码助手合作开发了此设计，仍需进一步研究。
AJAY DASH
🎸 ✈️ ❤️ 😴 😴

<img src="docs/figures/china_flag_waving.gif" alt="Flag of China" width="120">

---

<img src="docs/figures/marilyn.png" alt="Marilyn" width="160">
<img src="docs/figures/git_clone_now.gif" alt="GIT CLONE NOW !!" width="420">

# Arm Corstone SSE-320 FVP — Bare-Metal & Ethos-U85 NPU Examples

[![Platform](https://img.shields.io/badge/Platform-Arm%20Corstone--320%20(SSE--320)-blue.svg)](https://www.arm.com/products/silicon-ip-subsystems/corstone-320)
[![CPU](https://img.shields.io/badge/CPU-Cortex--M85-green.svg)](https://www.arm.com/products/silicon-ip-cpu/cortex-m/cortex-m85)
[![NPU](https://img.shields.io/badge/NPU-Ethos--U85%20(256%20MACs)-orange.svg)](https://www.arm.com/products/silicon-ip-cpu/ethos/ethos-u85)
[![Toolchain](https://img.shields.io/badge/Toolchain-Arm%20Compiler%206-red.svg)](https://developer.arm.com/Tools%20and%20Software/Arm%20Compiler%20for%20Embedded)

Bare-metal examples running on **`FVP_Corstone_SSE-320.exe`** (Arm Corstone-320 Ecosystem FVP with Cortex-M85 and Ethos-U85 NPU), built with **Arm Compiler 6** (`armclang`, `armasm`, `armlink`).

---

## 1. Hello World (Semihosting)

Prints `Hello World from the Corstone SSE-320 FVP!` through FVP semihosting (`bkpt 0xab`), with the visualization GUI and telnet popups disabled (`run.ps1`).

From PowerShell in the root folder:

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
powershell -ExecutionPolicy Bypass -File .\run.ps1
```

## 2. Ethos-U85 NPU 2-Layer INT8 CNN (`npu_demo/`)

Runs a quantized INT8 2-layer Convolutional Neural Network (`Conv2D 3x3 + ReLU` → `Conv2D 1x1 + ReLU`) on the **Ethos-U85 (256 MACs/cycle)** NPU at `0x50004000`, using a Vela 5.3.0 / Regor-compiled command stream (`npu_demo/cnn_model.h`) and shared ISRAM (`0x31000000`) tensor arena.

- **Architecture & Execution Flow PDF**: [docs/npu_execution_flow.pdf](docs/npu_execution_flow.pdf) (Page 1: System Block Diagram, Page 2: Compilers & `build.ps1`/`run.ps1` Breakdown, Page 3: CPU Boot → ROM Weights/Cmds → NPU Processing → Shared ISRAM Output → Semihosting Print)

From PowerShell in `npu_demo/`:

```powershell
cd npu_demo
powershell -ExecutionPolicy Bypass -File .\build.ps1
powershell -ExecutionPolicy Bypass -File .\run.ps1
```
