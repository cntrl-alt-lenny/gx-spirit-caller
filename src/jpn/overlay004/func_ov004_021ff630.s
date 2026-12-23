; func_ov004_021ff630 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .global func_ov004_021ff630
        .arm
func_ov004_021ff630:
    cmp r0, #0x1
    bne .L_2c
    ldr r3, _LIT0
    ldr r2, [r3]
    ldr r0, [r3]
    and ip, r2, #0x1f00
    bic r2, r0, #0x1f00
    orr r0, r1, ip, lsr #0x8
    orr r0, r2, r0, lsl #0x8
    str r0, [r3]
    bx lr
.L_2c:
    mov r3, #0x4000000
    ldr r2, [r3]
    ldr r0, [r3]
    and ip, r2, #0x1f00
    bic r2, r0, #0x1f00
    orr r0, r1, ip, lsr #0x8
    orr r0, r2, r0, lsl #0x8
    str r0, [r3]
    bx lr
_LIT0: .word 0x04001000
