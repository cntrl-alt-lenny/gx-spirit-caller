; func_ov000_021b49ec - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_020b3a7c
        .global func_ov000_021b49ec
        .arm
func_ov000_021b49ec:
    stmdb sp!, {r0, r1, r2, r3}
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, lr}
    sub sp, sp, #0x4
    mov r5, r0
    ldr r0, [r5, #0x3c]
    ldrsh r6, [sp, #0x30]
    ldrsh r4, [sp, #0x32]
    mov r3, r0, lsr #0x10
    mov r2, r0, lsl #0x10
    mla r0, r4, r3, r6
    ldr r4, [r1]
    mov r1, r2, lsr #0x10
    bl func_020b3a7c
    mov r0, #0xc
    mul r0, r1, r0
    ldr r1, [r5, #0x38]
    mov ip, #0x0
    add r2, r1, r0
    ldr lr, [r2, #0x4]
    ldr r3, [r1, r0]
    cmp lr, #0x0
    ble .L_c4
    ldrh r2, [sp, #0x30]
    ldrh r1, [sp, #0x32]
    mov r6, ip
    mov r7, #0x1
    mov r5, #0xc
.L_6c:
    ldrh r0, [r3]
    strh r2, [sp]
    ldrsh r8, [sp]
    mul sl, r0, r5
    ldrsh r9, [r4, sl]
    strh r1, [sp, #0x2]
    add r0, r4, sl
    cmp r9, r8
    ldreqsh r9, [r0, #0x2]
    ldreqsh r8, [sp, #0x2]
    cmpeq r9, r8
    moveq r8, r7
    movne r8, r6
    cmp r8, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, lr}
    addne sp, sp, #0x10
    bxne lr
    add ip, ip, #0x1
    cmp ip, lr
    add r3, r3, #0x2
    blt .L_6c
.L_c4:
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, lr}
    add sp, sp, #0x10
    bx lr
