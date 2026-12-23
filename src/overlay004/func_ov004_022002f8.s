; func_ov004_022002f8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cb0
        .global func_ov004_022002f8
        .arm
func_ov004_022002f8:
    ldr r2, _LIT0
    ldr r2, [r2]
    add r0, r2, r0, lsl #0xa
    add r0, r0, r1, lsl #0x3
    bx lr
_LIT0: .word data_ov004_02293cb0
