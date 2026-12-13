# `arch/arm/` — ARM Architecture

Placeholder architecture tree for future ARM Cortex-M (and other ARM) targets.

## Layout

- `include/` — ARM CMSIS-free core primitives (SysTick, NVIC, barrier intrinsics, IRQ masking).
- `core/` — Cortex-M vector tables, fault handlers, and RTOS PendSV/SVC context switch assembly.
- `mach/` — SoC-specific subdirectories (e.g., `mach/stm32f4/`, `mach/rp2040/`).
