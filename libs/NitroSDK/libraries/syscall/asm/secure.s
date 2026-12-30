// The BIOS calls. They lie in the first 2 KB of the ARM9 code, with filler between them that looks random. The order of the calls
// and the filler differ from game to game. Each call has its own section, so that delinks.txt can leave out the filler.

    .option alignment off // The assembler would fill up every section to a multiple of 4 bytes

    .macro svc_start name
    .section .svc_\name, 2, 1, 6 // Alignment 2, SHT_PROGBITS, SHF_ALLOC | SHF_EXECINSTR
    .thumb
    .global SVC_\name
    .type SVC_\name, @function
SVC_\name:
    .endm

    .macro svc_end name
    bx lr
    .size SVC_\name, . - SVC_\name
    .endm

    .section .secure_start, 2, 1, 2
    .short 0xdeff, 0xe7ff, 0xdeff, 0xe7ff // The ROM has an ID here. The BIOS checks it and leaves this pattern.
    .short 0xdeff, 0xe7ff, 0xdeff
    .short 0x37b5 // CRC-16 of the rest of the 2 KB, with the start value 0xffff

    svc_start CpuSetFast
    swi 12
    svc_end CpuSetFast

    svc_start UncompressRL16FromDevice
    swi 21
    svc_end UncompressRL16FromDevice

    svc_start WaitByLoop
    swi 3
    svc_end WaitByLoop

    svc_start Div
    swi 9
    svc_end Div

    svc_start UncompressHuffmanFromDevice
    swi 19
    svc_end UncompressHuffmanFromDevice

    svc_start DivRem
    swi 9
    add r0, r1, #0
    svc_end DivRem

    svc_start IsMmemExpanded
    swi 15
    svc_end IsMmemExpanded

    svc_start Sqrt
    swi 13
    svc_end Sqrt

    svc_start Halt
    swi 6
    svc_end Halt

    svc_start WaitVBlankIntr
    mov r2, #0
    swi 5
    svc_end WaitVBlankIntr

    svc_start UncompressLZ8
    swi 17
    svc_end UncompressLZ8

    svc_start UncompressRL8
    swi 20
    svc_end UncompressRL8

    svc_start WaitIntr
    mov r2, #0
    swi 4
    svc_end WaitIntr

    svc_start GetCRC16
    swi 14
    svc_end GetCRC16

    svc_start SoftReset
    swi 0
    svc_end SoftReset

    svc_start UncompressLZ16FromDevice
    swi 18
    svc_end UncompressLZ16FromDevice

    svc_start CpuSet
    swi 11
    svc_end CpuSet

    svc_start UnpackBits
    swi 16
    svc_end UnpackBits

    .section .secure_end, 2, 1, 2
    .short 0
