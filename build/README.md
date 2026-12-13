# `build/` — Firmware Build Output Directory

All CMake + Ninja build trees and compiled firmware artifacts are generated inside `build/<preset>/`.

Example layout once code builds are enabled:

```text
build/
└── esp8266-nodemcu-blinky/
    ├── build.ninja
    ├── compile_commands.json
    ├── generated/include/uc/uc_autoconf.h
    └── firmware/
        ├── blinky.elf
        ├── blinky.map
        ├── blinky-0x00000.bin
        └── blinky-0x10000.bin
```

Everything inside `build/` (except this `README.md`) is ignored by Git (`.gitignore`).
