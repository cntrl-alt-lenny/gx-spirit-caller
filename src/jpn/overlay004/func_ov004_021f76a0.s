; func_ov004_021f76a0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939c8
        .global func_ov004_021f76a0
        .arm
func_ov004_021f76a0:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1a]
    bx lr
_LIT0: .word data_ov004_022939c8
