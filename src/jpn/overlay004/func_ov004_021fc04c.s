; func_ov004_021fc04c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a08
        .global func_ov004_021fc04c
        .arm
func_ov004_021fc04c:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    bx lr
_LIT0: .word data_ov004_02293a08
