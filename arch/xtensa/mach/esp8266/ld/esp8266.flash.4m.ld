/*
 * @file    esp8266.flash.4m.ld
 * @brief   Direct ROM boot linker script for 4 MB ESP8266 boards (NodeMCU / D1 Mini).
 * @details Defines physical memory regions and places code/data sections:
 *            - IRAM (0x40100000, 32 KB): Vectors, crt0, ISRs, context switch
 *            - DRAM (0x3FFE8000, 80 KB): .data, .rodata (byte-safe), .bss, heap
 *            - IROM (0x40210000, 960 KB): Bulk cached flash code (.irom0.text)
 *
 *          Flash v1 image output:
 *            - <app>-0x00000.bin -> Loaded by Mask ROM into IRAM & DRAM
 *            - <app>-0x10000.bin -> Memory-mapped via SPI cache at 0x40210000
 */

MEMORY
{
    dport0_0_seg : org = 0x3FF00000, len = 0x10
    dram0_0_seg  : org = 0x3FFE8000, len = 0x14000 /* 80 KB usable DRAM (stack above 0x3FFFC000) */
    iram1_0_seg  : org = 0x40100000, len = 0x8000  /* 32 KB IRAM (with 32 KB SPI flash cache) */
    irom0_0_seg  : org = 0x40210000, len = 0xF0000 /* ~960 KB SPI flash cached execution window */
}

ENTRY(call_user_start)

/* 16-byte-aligned initial stack pointer near top of DRAM */
PROVIDE(_stack_top = 0x3FFFFFF0);

SECTIONS
{
    /* 1. IRAM: 256-byte aligned vector table at 0x40100000 + hot IRAM code */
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

    /* 2. DRAM: Initialized data, read-only strings/tables, and zeroed BSS */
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

    /* 3. IROM: Flash-cached bulk code mapped at 0x40210000 by Cache_Read_Enable */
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
