; func_ov004_021fccb8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .global func_ov004_021fccb8
        .arm
func_ov004_021fccb8:
    ldr r1, _LIT0
    mov r2, #0x0
    str r0, [r1]
    str r2, [r0, #0x40]
    ldr r0, [r1]
    add r0, r0, #0x1000
    str r2, [r0, #0x3a8]
    ldr r0, [r1]
    add r0, r0, #0x1000
    str r2, [r0, #0x3ac]
    ldr r0, [r1]
    add r0, r0, #0x1000
    str r2, [r0, #0x3b0]
    bx lr
_LIT0: .word data_ov004_02293c68
