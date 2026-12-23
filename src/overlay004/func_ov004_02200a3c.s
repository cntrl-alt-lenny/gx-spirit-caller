; func_ov004_02200a3c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cec
        .global func_ov004_02200a3c
        .arm
func_ov004_02200a3c:
    ldr r2, _LIT0
    ldr r2, [r2]
    add r0, r2, r0, lsl #0x6
    strb r1, [r0, #0x38]
    bx lr
_LIT0: .word data_ov004_02293cec
