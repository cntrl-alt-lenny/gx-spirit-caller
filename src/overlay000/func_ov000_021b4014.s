; func_ov000_021b4014 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_0208bfa8
        .extern func_0208c45c
        .extern func_ov000_021b3c78
        .extern func_ov000_021b3d9c
        .global func_ov000_021b4014
        .arm
func_ov000_021b4014:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x60
    mov r6, r0
    add r0, sp, #0x24
    mov r1, r6
    mov r2, #0x0
    bl func_ov000_021b3c78
    add r0, sp, #0x24
    add r3, sp, #0x48
    ldmia r0, {r0, r1, r2}
    stmia r3, {r0, r1, r2}
    ldr r0, [r6, #0x8]
    mov r4, #0x1
    sub r2, r0, #0x1
    cmp r2, #0x1
    ble .L_22c
    mov r5, #0x1c
    mov r7, #0x0
    mov fp, #0x800
.L_4c:
    add r0, sp, #0x18
    mov r1, r6
    mov r2, r4
    bl func_ov000_021b3d9c
    ldr r1, [sp, #0x18]
    ldr r0, [sp, #0x1c]
    str r1, [sp, #0x3c]
    ldr r1, [sp, #0x20]
    str r0, [sp, #0x40]
    str r1, [sp, #0x44]
    add r0, sp, #0xc
    mov r1, r6
    mov r2, r4
    bl func_ov000_021b3c78
    ldr lr, [sp, #0xc]
    ldr ip, [sp, #0x10]
    ldr r3, [sp, #0x14]
    str lr, [sp, #0x30]
    str ip, [sp, #0x34]
    str r3, [sp, #0x38]
    ldr r1, [r6]
    ldr r0, [sp, #0x3c]
    add r1, r1, r5
    ldr r1, [r1, #0x18]
    ldr sl, [sp, #0x40]
    smull r2, r1, r0, r1
    mov r0, #0x800
    adds r0, r2, r0
    adc r1, r1, #0x0
    mov r0, r0, lsr #0xc
    orr r0, r0, r1, lsl #0x14
    str r0, [sp, #0x3c]
    ldr r1, [r6]
    ldr r8, [sp, #0x44]
    add r1, r1, r5
    ldr r2, [r1, #0x18]
    add r0, sp, #0x3c
    smull r9, r2, sl, r2
    adds sl, r9, #0x800
    adc r2, r2, #0x0
    mov r9, sl, lsr #0xc
    orr r9, r9, r2, lsl #0x14
    str r9, [sp, #0x40]
    ldr r9, [r6]
    add r1, sp, #0x30
    add r9, r9, r5
    ldr r9, [r9, #0x18]
    add r2, sp, #0x54
    smull sl, r9, r8, r9
    adds sl, sl, #0x800
    adc r8, r9, #0x0
    mov r9, sl, lsr #0xc
    orr r9, r9, r8, lsl #0x14
    str r9, [sp, #0x44]
    ldr r8, [r6]
    add r8, r8, r5
    ldr r8, [r8, #-0x4]
    smull r9, r8, lr, r8
    adds r9, r9, #0x800
    adc r8, r8, #0x0
    mov r9, r9, lsr #0xc
    orr r9, r9, r8, lsl #0x14
    str r9, [sp, #0x30]
    ldr r8, [r6]
    add r8, r8, r5
    ldr r8, [r8, #-0x4]
    smull sl, r9, ip, r8
    adds sl, sl, #0x800
    adc r8, r9, #0x0
    mov r9, sl, lsr #0xc
    orr r9, r9, r8, lsl #0x14
    str r9, [sp, #0x34]
    ldr r8, [r6]
    add r8, r8, r5
    ldr r8, [r8, #-0x4]
    smull r9, r8, r3, r8
    adds r9, r9, fp
    adc r3, r8, r7
    mov r8, r9, lsr #0xc
    orr r8, r8, r3, lsl #0x14
    str r8, [sp, #0x38]
    bl func_0208c45c
    ldr r1, [r6]
    ldr r0, [sp, #0x54]
    add r1, r1, r5
    ldr r9, [r1, #-0x4]
    ldr r8, [r1, #0x18]
    add r1, r9, r8
    bl func_0208bfa8
    str r0, [sp, #0x54]
    ldr r0, [sp, #0x58]
    add r1, r9, r8
    bl func_0208bfa8
    str r0, [sp, #0x58]
    ldr r0, [sp, #0x5c]
    add r1, r9, r8
    bl func_0208bfa8
    str r0, [sp, #0x5c]
    sub r1, r4, #0x1
    ldr r2, [r6]
    mov r0, #0x1c
    mla r2, r1, r0, r2
    ldr r0, [sp, #0x48]
    add r4, r4, #0x1
    str r0, [r2, #0xc]
    ldr r0, [sp, #0x4c]
    add r5, r5, #0x1c
    str r0, [r2, #0x10]
    ldr r0, [sp, #0x50]
    str r0, [r2, #0x14]
    ldr r0, [sp, #0x58]
    ldr r1, [sp, #0x54]
    str r0, [sp, #0x4c]
    ldr r0, [sp, #0x5c]
    str r1, [sp, #0x48]
    str r0, [sp, #0x50]
    ldr r0, [r6, #0x8]
    sub r2, r0, #0x1
    cmp r4, r2
    blt .L_4c
.L_22c:
    add r0, sp, #0x0
    mov r1, r6
    bl func_ov000_021b3d9c
    ldr r0, [r6, #0x8]
    ldr r2, [r6]
    sub r1, r0, #0x1
    mov r0, #0x1c
    mla r2, r1, r0, r2
    ldr r1, [sp]
    str r1, [r2, #0xc]
    ldr r1, [sp, #0x4]
    str r1, [r2, #0x10]
    ldr r1, [sp, #0x8]
    str r1, [r2, #0x14]
    ldr r1, [r6, #0x8]
    ldr r2, [r6]
    sub r1, r1, #0x2
    mla r2, r1, r0, r2
    ldr r0, [sp, #0x48]
    str r0, [r2, #0xc]
    ldr r0, [sp, #0x4c]
    str r0, [r2, #0x10]
    ldr r0, [sp, #0x50]
    str r0, [r2, #0x14]
    add sp, sp, #0x60
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
