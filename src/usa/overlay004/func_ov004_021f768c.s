; func_ov004_021f768c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939c8
        .global func_ov004_021f768c
        .arm
func_ov004_021f768c:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1d]
    bx lr
_LIT0: .word data_ov004_022939c8
