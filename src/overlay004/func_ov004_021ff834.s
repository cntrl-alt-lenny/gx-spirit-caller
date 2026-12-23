; func_ov004_021ff834 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_021ff834
        .arm
func_ov004_021ff834:
    cmp r0, #0x1
    bne .L_30
    ldr r3, _LIT0
    mvn r0, r1
    ldr r2, [r3]
    ldr r1, [r3]
    and r2, r2, #0x1f00
    bic r1, r1, #0x1f00
    and r0, r0, r2, lsr #0x8
    orr r0, r1, r0, lsl #0x8
    str r0, [r3]
    bx lr
.L_30:
    mov r3, #0x4000000
    ldr r0, [r3]
    ldr r2, [r3]
    and ip, r0, #0x1f00
    mvn r0, r1
    bic r1, r2, #0x1f00
    and r0, r0, ip, lsr #0x8
    orr r0, r1, r0, lsl #0x8
    str r0, [r3]
    bx lr
_LIT0: .word 0x04001000
