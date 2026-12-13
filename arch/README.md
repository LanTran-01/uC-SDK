# `arch/` — CPU Architectures & SoC Support

Linux-style architecture tree separating ISA/CPU-core internals from silicon-specific (`mach/`) support.

## Structure

- `arch/xtensa/` — Xtensa ISA core (starting with LX106) and `mach/esp8266/` (primary bring-up target).
- `arch/arm/` — ARM Cortex-M / Cortex-R / Cortex-A architecture scaffolding.
- `arch/riscv/` — Future RISC-V (`rv32i/imc`) architecture placeholder.

## Ownership Rules

- **ISA core (`arch/<isa>/`)**: CPU register access, interrupt enable/disable primitives, atomic barriers, exception vectors, and RTOS context-switch assembly.
- **SoC / Machine (`arch/<isa>/mach/<soc>/`)**: Boot entry (`crt0`), linker scripts (`.ld`), MMIO register maps, ROM symbol tables, clock/reset initialization, and IRQ controller routing.
- **Keep out**: Portable peripheral APIs belong in `include/uc/driver/`; reusable peripheral drivers belong in `driver/<subsystem>/`; board-level pinouts and crystal/flash defaults belong in `boards/`.
