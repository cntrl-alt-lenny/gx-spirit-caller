; func_ov004_021fc2c0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .global func_ov004_021fc2c0
        .arm
func_ov004_021fc2c0:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrh r0, [r0, #0x52]
    bx lr
_LIT0: .word data_ov004_02293c68
