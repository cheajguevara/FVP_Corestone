# Corstone SSE-320 Hello World

This bare-metal example builds with the Arm Compiler 6 toolchain installed by
Keil MDK and prints through FVP semihosting.

From PowerShell in this folder:

```powershell
.\build.ps1
.\run.ps1
```

The FVP is configured to run the Cortex-M85 application for 10,000 cycles and
stop. The message should appear in the terminal output.
