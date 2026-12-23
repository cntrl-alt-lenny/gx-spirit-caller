; func_ov004_021e7684 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938d8
        .global func_ov004_021e7684
        .arm
func_ov004_021e7684:
    ldr r1, _LIT0
    ldr r1, [r1]
    mov r1, r1, lsr #0x4
    ands r0, r1, r0
    movne r0, #0x1
    moveq r0, #0x0
    bx lr
_LIT0: .word data_ov004_022938d8
