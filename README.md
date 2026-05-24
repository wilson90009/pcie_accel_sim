# PCIe Accelerator Simulator

This is a small functional simulator for a PCIe-style accelerator. It models
the hardware/software interface that firmware or a low-level driver would use:

- MMIO registers
- PCIe config space
- BAR0 assignment during enumeration
- PCIe memory-space enable
- BAR0 MMIO register access through a simulated root complex
- command descriptors
- DMA-like reads and writes
- completion interrupts
- telemetry counters
- device error states

The simulated accelerator performs vector addition:

```text
dst[i] = src_a[i] + src_b[i]
```

## Build

```powershell
cmake -S . -B build
cmake --build build
```

## Run

```powershell
.\build\pcie_accelerator_sim.exe
```

## Why This Project Is Useful

This project is intentionally small, but it maps to real platform-infrastructure
work: defining a register interface, modeling device behavior, writing
firmware-style validation code, and debugging simulated hardware state.
