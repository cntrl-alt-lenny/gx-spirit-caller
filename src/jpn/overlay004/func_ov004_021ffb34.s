; func_ov004_021ffb34 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a30
        .extern data_ov004_02293a34
        .extern func_0208bca0
        .extern func_02099b5c
        .extern func_02099efc
        .extern func_ov004_021ff2fc
        .global func_ov004_021ffb34
        .arm
func_ov004_021ffb34:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    ldr r0, _LIT0
    mov r4, #0x0
    ldr r0, [r0]
    ldrb r0, [r0, #0x38]
    mov r0, r0, lsl #0x1f
    movs r0, r0, lsr #0x1f
    movne r6, #0x1
    moveq r6, #0x0
    bl func_02099efc
    ldr r7, _LIT0
    mov r5, r4
    ldr r3, [r7]
    mov r8, #0x5
    ldrh r2, [r3, #0x28]
    ldrh r1, [r3, #0x2a]
    strh r2, [r3, #0x2c]
    strh r1, [r3, #0x2e]
.L_4c:
    ldr r1, [r7]
    add r1, r1, r0, lsl #0x3
    ldrh r2, [r1, #0x4]
    cmp r2, #0x1
    bne .L_94
    ldrh r2, [r1, #0x6]
    cmp r2, #0x0
    bne .L_94
    add r0, sp, #0x0
    mov r4, #0x1
    bl func_02099b5c
    ldr r1, _LIT0
    ldrh r0, [sp]
    ldr r2, [r1]
    ldrh r1, [sp, #0x2]
    add r2, r2, #0x28
    bl func_ov004_021ff2fc
    b .L_ac
.L_94:
    mov r1, r8
    add r5, r5, #0x1
    add r0, r0, #0x4
    bl func_0208bca0
    cmp r5, #0x4
    blt .L_4c
.L_ac:
    ldr r1, _LIT0
    eor r7, r4, r6
    ldr r5, [r1]
    and r0, r4, r7
    ldrb r3, [r5, #0x38]
    and r2, r0, #0xff
    and r0, r6, r7
    bic r3, r3, #0x2
    and r2, r2, #0x1
    orr r2, r3, r2, lsl #0x1
    strb r2, [r5, #0x38]
    ldr r5, [r1]
    and r0, r0, #0xff
    ldrb r3, [r5, #0x38]
    and r2, r0, #0x1
    cmp r4, #0x0
    bic r3, r3, #0x8
    orr r2, r3, r2, lsl #0x3
    strb r2, [r5, #0x38]
    ldr r3, [r1]
    and r0, r4, #0x1
    ldrb r2, [r3, #0x38]
    addeq sp, sp, #0x8
    bic r2, r2, #0x1
    orr r0, r2, r0
    strb r0, [r3, #0x38]
    ldr r3, [r1]
    moveq r1, #0x0
    ldrb r2, [r3, #0x38]
    mov r0, r2, lsl #0x1e
    mov r0, r0, lsr #0x1f
    bic r2, r2, #0x4
    and r0, r0, #0x1
    orr r0, r2, r0, lsl #0x2
    strb r0, [r3, #0x38]
    ldreq r0, _LIT1
    streqb r1, [r0]
    ldmeqia sp!, {r4, r5, r6, r7, r8, pc}
    ldr r0, _LIT1
    ldrb r2, [r0]
    add r2, r2, #0x1
    strb r2, [r0]
    ldrb r2, [r0]
    cmp r2, #0x28
    ldreq r1, [r1]
    addeq sp, sp, #0x8
    ldreqb r0, [r1, #0x38]
    orreq r0, r0, #0x4
    streqb r0, [r1, #0x38]
    ldmeqia sp!, {r4, r5, r6, r7, r8, pc}
    cmp r2, #0x2f
    addne sp, sp, #0x8
    ldmneia sp!, {r4, r5, r6, r7, r8, pc}
    ldr r3, [r1]
    mov r1, #0x28
    ldrb r2, [r3, #0x38]
    orr r2, r2, #0x4
    strb r2, [r3, #0x38]
    strb r1, [r0]
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293a34
_LIT1: .word data_ov004_02293a30
