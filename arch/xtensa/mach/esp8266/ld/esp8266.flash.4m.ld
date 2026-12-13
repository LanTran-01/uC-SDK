/*
 * ESP8266 Direct ROM Boot Linker Script (4 MB Flash: NodeMCU / Wemos D1 Mini)
 *
 * Flash image layout (v1 direct ROM boot):
 *   - 0x00000.bin -> Loaded by Mask ROM into IRAM (0x40100000) & DRAM (0x3FFE8000)
 *   - 0x10000.bin -> Memory-mapped via SPI instruction cache at IROM (0x40210000)
 */

MEMORY
{
    dport0_0_seg : org = 0x3FF00000, len = 0x10
    dram0_0_seg  : org = 0x3FFE8000, len = 0x14000 /* 80 KB usable DRAM (boot stack above 0x3FFFC000) */
    iram1_0_seg  : org = 0x40100000, len = 0x8000  /* 32 KB IRAM (with 32 KB SPI flash cache enabled) */
    irom0_0_seg  : org = 0x40210000, len = 0xF0000 /* ~960 KB cached flash execution window */
}

ENTRY(call_user_start)

/* 16-byte-aligned initial stack pointer near top of DRAM */
PROVIDE(_stack_top = 0x3FFFFFF0);

SECTIONS
{
    /*
     * 1. IRAM: Exception vectors (256-byte aligned at 0x40100000),
     *    entry point (call_user_start), ISRs, and context switch routines.
     */
    .iram.vectors : ALIGN(0x100)
    {
        _iram_start = ABSOLUTE(.);
        KEEP(*(.iram.vectors))
    } > iram1_0_seg

    .iram.text : ALIGN(4)
    {
        _iram_text_start = ABSOLUTE(.);
        KEEP(*(.entry.literal .entry.text))
        *(.iram.literal .iram.literal.*)
        *(.iram.text .iram.text.*)
        . = ALIGN(4);
        _iram_text_end = ABSOLUTE(.);
    } > iram1_0_seg

    /*
     * 2. DRAM: Initialized data, read-only data (kept in DRAM so unaligned
     *    byte reads of strings/tables never trigger LX106 LoadStoreError),
     *    and zero-initialized BSS.
     */
    .data : ALIGN(4)
    {
        _data_start = ABSOLUTE(.);
        *(.dram.data .dram.data.*)
        *(.data .data.*)
        . = ALIGN(4);
        _data_end = ABSOLUTE(.);
    } > dram0_0_seg

    .rodata : ALIGN(4)
    {
        _rodata_start = ABSOLUTE(.);
        *(.rodata .rodata.*)
        *(.gnu.linkonce.r.*)
        . = ALIGN(4);
        _rodata_end = ABSOLUTE(.);
    } > dram0_0_seg

    .bss (NOLOAD) : ALIGN(4)
    {
        _bss_start = ABSOLUTE(.);
        *(.bss .bss.*)
        *(.sbss .sbss.*)
        *(COMMON)
        . = ALIGN(4);
        _bss_end = ABSOLUTE(.);
    } > dram0_0_seg

    _heap_start = ABSOLUTE(_bss_end);
    _heap_end   = ORIGIN(dram0_0_seg) + LENGTH(dram0_0_seg);

    /*
     * 3. IROM (SPI Flash Cache): Bulk SDK, driver, RTOS non-ISR, app, and
     *    Rust code. Mapped by Cache_Read_Enable(0, 0, 1) to 0x40210000.
     */
    .irom0.text : ALIGN(4)
    {
        _irom0_text_start = ABSOLUTE(.);
        *(.irom0.literal .irom0.literal.*)
        *(.irom0.text .irom0.text.*)
        *(.irom.rodata .irom.rodata.*)
        *(.literal .literal.* .text .text.*)
        *(.gnu.linkonce.t.*)
        . = ALIGN(4);
        _irom0_text_end = ABSOLUTE(.);
    } > irom0_0_seg

    /DISCARD/ :
    {
        *(.eh_frame)
        *(.comment)
    }
}
