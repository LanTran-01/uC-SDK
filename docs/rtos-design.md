# RTOS & OSAL Design (`rtos/`)

## 1. Architecture Overview

`uC-SDK` decouples applications and drivers from any specific scheduler by defining a compact **OS Abstraction Layer (OSAL)** in `include/uc/rtos/`. At CMake configure time (`-DUC_RTOS=<backend>`), one backend in `rtos/` is compiled and linked:

```mermaid
flowchart TD
    APP["app/ & driver/\n(#include <uc/rtos/...>)"]
    OSAL["include/uc/rtos/\n(task.h, mutex.h, sem.h, queue.h, time.h)"]
    NONE["rtos/none/\nBare-metal backend"]
    UCRTOS["rtos/uc_rtos/\nCustom preemptive RTOS"]
    FREERTOS["rtos/port/freertos/\nFuture FreeRTOS adapter"]
    ARCH["include/uc/arch/context.h\n-> arch/xtensa/core/lx106/ or arch/arm/core/"]

    APP --> OSAL
    OSAL --> NONE
    OSAL --> UCRTOS
    OSAL --> FREERTOS
    NONE --> ARCH
    UCRTOS --> ARCH
    FREERTOS --> ARCH
```

---

## 2. Backend Profiles

### 2.1 `rtos/none/` (Bare-Metal Bring-Up Backend)
- **Purpose**: Zero-overhead bring-up for `app/blinky` and `app/uart_console` before a preemptive scheduler exists.
- **Provides**:
  - `uc_irq_lock()` / `uc_irq_unlock()` critical sections (forwarding to `include/uc/arch/irq.h`).
  - `uc_time_ms()` / `uc_delay_ms()` / `uc_delay_us()` backed by `driver/timer` or CPU `CCOUNT`.
  - Stub/no-op single-threaded mutexes so portable drivers compile unchanged.
- **Tasking APIs**: Calling multi-task creation APIs fails cleanly at compile time or returns `-UC_ENOSYS`.

### 2.2 `rtos/uc_rtos/` (Custom Minimal Preemptive RTOS)
Built from scratch specifically to fit comfortably in ESP8266's ~80 KB DRAM and 32 KB IRAM while porting cleanly to ARM Cortex-M:
- **Scheduling Model**: Priority-based preemptive scheduler with round-robin time slicing among equal-priority tasks (e.g., 16 or 32 priority levels using a single `uint32_t` ready bitmap + `clz`/`nsau` O(1) lookup).
- **Static-First Memory Model**: All Task Control Blocks (`uc_task_t`), task stacks, queues, mutexes, and semaphores support static allocation (no mandatory `malloc`).
- **Core Primitives**:
  - Tasks: `create`, `yield`, `delay_ms`, `suspend`, `resume`, `self`, idle task hook (CPU `waiti` / `wfi` sleep).
  - Synchronization: Binary & counting semaphores, priority-inheriting mutexes, event flags.
  - IPC: Fixed-size ring-buffer message queues (`uc_queue_send` / `uc_queue_recv` with timeout and `_from_isr` variants).
  - Software Timers: Tick-driven one-shot & periodic timers.
- **Memory Budget Goal**: < 4 KB IRAM, < 1 KB kernel static DRAM (excluding user task stacks).

### 2.3 `rtos/port/freertos/` (Optional Future Adapter)
- Reserved adapter mapping `include/uc/rtos/` to FreeRTOS APIs (`xTaskCreateStatic`, `xQueueCreateStatic`, `xSemaphoreCreateMutexStatic`).
- Particularly valuable if `vendor/` ESP8266 Wi-Fi binary blobs are integrated later, as Espressif's Wi-Fi stack expects RTOS-style timer/queue/task primitives.

---

## 3. Architecture Context-Switch Contract (`include/uc/arch/context.h`)

To keep `rtos/uc_rtos/` 100% architecture-independent C code, every architecture under `arch/<isa>/` implements just **five** low-level primitives:

| Primitive | Responsibility | Xtensa LX106 (`arch/xtensa/core/lx106/`) | ARM Cortex-M (`arch/arm/core/`) |
|---|---|---|---|
| `uc_arch_irq_lock()` / `unlock()` | Mask/restore interrupts atomically | `rsil` / `wsr.ps` | `cpsid i` / `msr primask` |
| `uc_arch_stack_init(top, entry, arg)` | Craft initial synthetic exception frame on a new task's stack | Call0 ABI frame (`a0..a15`, `PC`, `PS`, `SAR`) | Hardware frame (`r0-r3,r12,lr,pc,xpsr`) + `r4-r11` |
| `uc_arch_start_first_task(sp)` | Load first task's SP, restore frame, enable IRQs, jump to task | Restore LX106 frame & `rfe` | Set `PSP`, switch Thread mode, `svc 0` |
| `uc_arch_yield()` | Request deferred context switch | Assert software IRQ (`INUM_SOFT`, bit 7 in `INTSET`) | Set `PENDSVSET` in `ICSR` |
| `uc_arch_tick_init(hz, cb)` | Configure periodic RTOS tick interrupt | FRC1 hardware timer (or `CCOMPARE0`) | ARM `SysTick` |

> **ESP8266 IRAM Requirement**: The entire LX106 interrupt dispatcher, `uc_arch_yield()`, context save/restore assembly, and the scheduler's `uc_rtos_pick_next()` path **must** be placed in `UC_IRAM_TEXT`.
