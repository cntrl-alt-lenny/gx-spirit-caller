; func_ov004_021f8d70 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c3c
        .global func_ov004_021f8d70
        .arm
func_ov004_021f8d70:
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    moveq r0, #0x1
    bxeq lr
    ldrb r0, [r0, #0x18]
    cmp r0, #0x0
    moveq r0, #0x1
    movne r0, #0x0
    bx lr
_LIT0: .word data_ov004_02293c3c
