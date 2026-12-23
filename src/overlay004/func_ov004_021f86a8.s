; func_ov004_021f86a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .global func_ov004_021f86a8
        .arm
func_ov004_021f86a8:
    ldr r1, _LIT0
    ldr r1, [r1]
    add r0, r1, r0, lsl #0x8
    ldrb r0, [r0, #0xe7]
    bx lr
_LIT0: .word data_ov004_02293c30
