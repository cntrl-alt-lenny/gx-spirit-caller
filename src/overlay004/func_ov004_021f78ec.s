; func_ov004_021f78ec - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c28
        .global func_ov004_021f78ec
        .arm
func_ov004_021f78ec:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1d]
    bx lr
_LIT0: .word data_ov004_02293c28
