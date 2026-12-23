; func_ov004_021f7668 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939c8
        .global func_ov004_021f7668
        .arm
func_ov004_021f7668:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x1e]
    bx lr
_LIT0: .word data_ov004_022939c8
