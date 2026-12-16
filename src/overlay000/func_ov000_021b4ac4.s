; func_ov000_021b4ac4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Copy32
        .extern Fill32
        .extern Task_InvokeLocked
        .extern Task_PostLocked
        .extern func_020b3a7c
        .extern func_ov000_021b49ec
        .global func_ov000_021b4ac4
        .arm
func_ov000_021b4ac4:
    stmdb sp!, {r0, r1, r2, r3}
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x14
    ldrh r3, [sp, #0x38]
    ldrh r2, [sp, #0x3a]
    sub r4, sp, #0x4
    strh r3, [r4]
    strh r2, [r4, #0x2]
    ldr r2, [r4]
    mov r5, r0
    mov r6, r1
    bl func_ov000_021b49ec
    cmp r0, #0x0
    addne sp, sp, #0x14
    ldmneia sp!, {r4, r5, r6, r7, r8, r9, lr}
    addne sp, sp, #0x10
    bxne lr
    ldrh r2, [sp, #0x38]
    ldrh r1, [sp, #0x3a]
    ldr r0, [sp, #0xc]
    strh r2, [sp, #0x4]
    strh r1, [sp, #0x6]
    ldrsh lr, [sp, #0x4]
    ldrsh ip, [sp, #0x6]
    bic r0, r0, #0x100000
    bic r4, r0, #0x200000
    ldr r1, [sp, #0x10]
    ldr r0, _LIT0
    ldr r2, [r6, #0x8]
    and r3, r1, r0
    ldr r1, [r6, #0x4]
    orr r0, r3, r0, lsl #0x14
    strh lr, [sp, #0x8]
    strh ip, [sp, #0xa]
    str r4, [sp, #0xc]
    str r0, [sp, #0x10]
    cmp r1, r2
    blt .L_f0
    mov r7, r2, lsl #0x1
    mov r0, #0xc
    mul r8, r7, r0
    ldr r4, [r6]
    mov r0, r8
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    str r0, [r6]
    mov r1, r0
    mov r2, r8
    mov r0, #0x0
    bl Fill32
    ldr r1, [r6, #0x8]
    mov r0, #0xc
    mul r2, r1, r0
    ldr r1, [r6]
    mov r0, r4
    bl Copy32
    mov r0, r4
    bl Task_InvokeLocked
    str r7, [r6, #0x8]
.L_f0:
    ldrh r2, [sp, #0x8]
    ldr r3, [r6, #0x4]
    mov r0, #0xc
    ldrh r1, [sp, #0xa]
    strh r2, [sp]
    mul r2, r3, r0
    strh r1, [sp, #0x2]
    ldr r3, [r6]
    ldrsh r1, [sp]
    ldrsh r0, [sp, #0x2]
    add r4, r3, r2
    strh r1, [r3, r2]
    strh r0, [r4, #0x2]
    ldr r1, [sp, #0xc]
    ldr r0, [sp, #0x10]
    str r1, [r4, #0x4]
    str r0, [r4, #0x8]
    ldr r0, [r6, #0x4]
    ldrsh ip, [sp, #0x8]
    add r0, r0, #0x1
    str r0, [r6, #0x4]
    ldr r1, [r5, #0x3c]
    sub r2, r0, #0x1
    ldrsh r4, [sp, #0xa]
    mov r0, r1, lsl #0x10
    mov r3, r1, lsr #0x10
    mov r1, r0, lsr #0x10
    mla r0, r4, r3, ip
    mov r2, r2, lsl #0x10
    mov r4, r2, lsr #0x10
    bl func_020b3a7c
    ldr r2, [r5, #0x38]
    mov r0, #0xc
    mla r5, r1, r0, r2
    ldmib r5, {r0, r1}
    cmp r0, r1
    blt .L_1d4
    mov r7, r1, lsl #0x1
    mov r9, r7, lsl #0x1
    ldr r8, [r5]
    mov r0, r9
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    str r0, [r5]
    mov r1, r0
    mov r2, r9
    mov r0, #0x0
    bl Fill32
    ldr r2, [r5, #0x8]
    ldr r1, [r5]
    mov r0, r8
    mov r2, r2, lsl #0x1
    bl Copy32
    mov r0, r8
    bl Task_InvokeLocked
    str r7, [r5, #0x8]
.L_1d4:
    ldr r0, [r5, #0x4]
    ldr r1, [r5]
    mov r0, r0, lsl #0x1
    strh r4, [r1, r0]
    ldr r1, [r5, #0x4]
    mov r0, #0xc
    add r1, r1, #0x1
    str r1, [r5, #0x4]
    ldr r2, [r6]
    ldr r1, [r6, #0x4]
    mla r0, r1, r0, r2
    sub r0, r0, #0xc
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, r9, lr}
    add sp, sp, #0x10
    bx lr
_LIT0: .word 0x000fffff
