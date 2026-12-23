; func_ov004_021fc2ac - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .global func_ov004_021fc2ac
        .arm
func_ov004_021fc2ac:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    bx lr
_LIT0: .word data_ov004_02293c68
