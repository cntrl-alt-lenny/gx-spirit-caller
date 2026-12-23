; func_ov004_022007dc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a8c
        .global func_ov004_022007dc
        .arm
func_ov004_022007dc:
    ldr r2, _LIT0
    ldr r2, [r2]
    add r0, r2, r0, lsl #0x6
    strb r1, [r0, #0x38]
    bx lr
_LIT0: .word data_ov004_02293a8c
