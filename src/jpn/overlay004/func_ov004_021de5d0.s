; func_ov004_021de5d0 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02292190
        .extern func_02092484
        .global func_ov004_021de5d0
        .thumb
func_ov004_021de5d0:
    add r1, r0, #0x0
    ldr r0, _LIT0
    mov r2, #0x0
    ldr r3, _LIT1
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_02292190
_LIT1: .word func_02092484
