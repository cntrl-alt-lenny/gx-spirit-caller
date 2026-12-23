; func_ov004_021ff474 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .global func_ov004_021ff474
        .arm
func_ov004_021ff474:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r0, #0x1
    bne .L_a8
    cmp r1, #0x0
    bne .L_60
    ldrh r0, [r2]
    ldrh r1, [r2, #0x4]
    ldrh r3, [r2, #0x2]
    ldrh lr, [r2, #0x6]
    mov r2, r0, lsl #0x8
    mov r0, r3, lsl #0x8
    and r2, r2, #0xff00
    and r1, r1, #0xff
    orr ip, r2, r1
    ldr r3, _LIT0
    and r2, r0, #0xff00
    and r1, lr, #0xff
    ldr r0, _LIT1
    strh ip, [r3]
    orr r1, r2, r1
    strh r1, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_60:
    ldrh r0, [r2]
    ldrh r1, [r2, #0x4]
    ldrh r3, [r2, #0x2]
    ldrh lr, [r2, #0x6]
    mov r2, r0, lsl #0x8
    mov r0, r3, lsl #0x8
    and r2, r2, #0xff00
    and r1, r1, #0xff
    orr ip, r2, r1
    ldr r3, _LIT2
    and r2, r0, #0xff00
    and r1, lr, #0xff
    ldr r0, _LIT3
    strh ip, [r3]
    orr r1, r2, r1
    strh r1, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_a8:
    cmp r1, #0x0
    bne .L_f8
    ldrh r0, [r2]
    ldrh r1, [r2, #0x4]
    ldrh r3, [r2, #0x2]
    ldrh lr, [r2, #0x6]
    mov r2, r0, lsl #0x8
    mov r0, r3, lsl #0x8
    and r2, r2, #0xff00
    and r1, r1, #0xff
    orr ip, r2, r1
    ldr r3, _LIT4
    and r2, r0, #0xff00
    and r1, lr, #0xff
    ldr r0, _LIT5
    strh ip, [r3]
    orr r1, r2, r1
    strh r1, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_f8:
    ldrh r0, [r2]
    ldrh r3, [r2, #0x2]
    ldrh r1, [r2, #0x4]
    ldrh lr, [r2, #0x6]
    mov r2, r0, lsl #0x8
    mov r0, r3, lsl #0x8
    and r2, r2, #0xff00
    and r1, r1, #0xff
    ldr r3, _LIT6
    orr ip, r2, r1
    and r2, r0, #0xff00
    and r1, lr, #0xff
    ldr r0, _LIT7
    strh ip, [r3]
    orr r1, r2, r1
    strh r1, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04001040
_LIT1: .word 0x04001044
_LIT2: .word 0x04001042
_LIT3: .word 0x04001046
_LIT4: .word 0x04000040
_LIT5: .word 0x04000044
_LIT6: .word 0x04000042
_LIT7: .word 0x04000046
