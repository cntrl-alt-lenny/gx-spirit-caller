; func_ov004_021ff888 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a34
        .global func_ov004_021ff888
        .arm
func_ov004_021ff888:
    ldr r1, _LIT0
    ldr r3, [r1]
    ldrb r1, [r3, #0x38]
    mov r1, r1, lsl #0x1f
    movs r1, r1, lsr #0x1f
    ldrneh r2, [r3, #0x28]
    ldrneh r1, [r3, #0x2a]
    strneh r2, [r0]
    strneh r1, [r0, #0x2]
    movne r0, #0x1
    bxne lr
    ldrh r2, [r3, #0x2c]
    ldrh r1, [r3, #0x2e]
    strh r2, [r0]
    strh r1, [r0, #0x2]
    mov r0, #0x0
    bx lr
_LIT0: .word data_ov004_02293a34
