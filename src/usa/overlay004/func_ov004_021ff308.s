; func_ov004_021ff308 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .global func_ov004_021ff308
        .arm
func_ov004_021ff308:
    cmp r1, #0x3
    addls pc, pc, r1, lsl #0x2
    bx lr
    b .L_1c
    b .L_6c
    b .L_bc
    b .L_10c
.L_1c:
    cmp r0, #0x1
    bne .L_48
    ldr r0, _LIT0
    cmp r3, #0x0
    ldrh r0, [r0]
    bic r0, r0, #0x3f
    orr r1, r0, r2
    ldr r0, _LIT0
    orrne r1, r1, #0x20
    strh r1, [r0]
    bx lr
.L_48:
    ldr r0, _LIT1
    cmp r3, #0x0
    ldrh r0, [r0]
    bic r0, r0, #0x3f
    orr r1, r0, r2
    ldr r0, _LIT1
    orrne r1, r1, #0x20
    strh r1, [r0]
    bx lr
.L_6c:
    cmp r0, #0x1
    bne .L_98
    ldr r0, _LIT0
    cmp r3, #0x0
    ldrh r0, [r0]
    bic r0, r0, #0x3f00
    orr r1, r0, r2, lsl #0x8
    ldr r0, _LIT0
    orrne r1, r1, #0x2000
    strh r1, [r0]
    bx lr
.L_98:
    ldr r0, _LIT1
    cmp r3, #0x0
    ldrh r0, [r0]
    bic r0, r0, #0x3f00
    orr r1, r0, r2, lsl #0x8
    ldr r0, _LIT1
    orrne r1, r1, #0x2000
    strh r1, [r0]
    bx lr
.L_bc:
    cmp r0, #0x1
    bne .L_e8
    ldr r0, _LIT2
    cmp r3, #0x0
    ldrh r0, [r0]
    bic r0, r0, #0x3f00
    orr r1, r0, r2, lsl #0x8
    ldr r0, _LIT2
    orrne r1, r1, #0x2000
    strh r1, [r0]
    bx lr
.L_e8:
    ldr r0, _LIT3
    cmp r3, #0x0
    ldrh r0, [r0]
    bic r0, r0, #0x3f00
    orr r1, r0, r2, lsl #0x8
    ldr r0, _LIT3
    orrne r1, r1, #0x2000
    strh r1, [r0]
    bx lr
.L_10c:
    cmp r0, #0x1
    bne .L_138
    ldr r0, _LIT2
    cmp r3, #0x0
    ldrh r0, [r0]
    bic r0, r0, #0x3f
    orr r1, r0, r2
    ldr r0, _LIT2
    orrne r1, r1, #0x20
    strh r1, [r0]
    bx lr
.L_138:
    ldr r0, _LIT3
    cmp r3, #0x0
    ldrh r0, [r0]
    bic r0, r0, #0x3f
    orr r1, r0, r2
    ldr r0, _LIT3
    orrne r1, r1, #0x20
    strh r1, [r0]
    bx lr
_LIT0: .word 0x04001048
_LIT1: .word 0x04000048
_LIT2: .word 0x0400104a
_LIT3: .word 0x0400004a
