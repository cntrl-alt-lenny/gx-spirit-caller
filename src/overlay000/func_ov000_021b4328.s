; func_ov000_021b4328 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_0208bfa8
        .extern func_0208c2e0
        .extern func_0208c428
        .global func_ov000_021b4328
        .arm
func_ov000_021b4328:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x18
    mov sl, r0
    ldr r0, [sl, #0x8]
    mov r8, #0x1
    sub r0, r0, #0x1
    cmp r0, #0x1
    addle sp, sp, #0x18
    ldmleia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
    mov r9, #0x1c
    add r7, sp, #0xc
    add r5, sp, #0x0
    mov r4, #0x0
    mov fp, #0x800
.L_38:
    ldr r3, [sl]
    sub r2, r8, #0x1
    mov r0, #0x1c
    mla r1, r2, r0, r3
    add r0, r3, r9
    mov r2, r7
    bl func_0208c428
    mov r0, r7
    bl func_0208c2e0
    ldr r1, [sl]
    add r1, r1, r9
    ldr r1, [r1, #-0x4]
    bl func_0208bfa8
    mov r6, r0
    ldr r2, [sl]
    add r1, r8, #0x1
    mov r0, #0x1c
    mla r0, r1, r0, r2
    add r1, r2, r9
    mov r2, r5
    bl func_0208c428
    mov r0, r5
    bl func_0208c2e0
    ldr r1, [sl]
    add r1, r1, r9
    ldr r1, [r1, #0x18]
    bl func_0208bfa8
    add r3, r6, r0
    smull r2, r1, r3, r3
    smull ip, r3, r6, r0
    mov r0, #0x800
    adds r6, ip, r0
    mov r0, #0x0
    adc r0, r3, r0
    mov r3, r6, lsr #0xc
    orr r3, r3, r0, lsl #0x14
    mov r0, r3, asr #0x1f
    mov r6, r0, lsl #0xe
    mov r0, #0x800
    adds ip, r0, r3, lsl #0xe
    orr r6, r6, r3, lsr #0x12
    mov r0, #0x0
    adc r3, r6, r0
    mov r0, ip, lsr #0xc
    orr r0, r0, r3, lsl #0x14
    adds r3, r2, #0x800
    adc r2, r1, #0x0
    mov r1, r3, lsr #0xc
    orr r1, r1, r2, lsl #0x14
    bl func_0208bfa8
    ldr r1, [sl]
    add r8, r8, #0x1
    add r1, r1, r9
    ldr r2, [r1, #0xc]
    smull r6, r3, r2, r0
    adds r6, r6, #0x800
    adc r2, r3, #0x0
    mov r3, r6, lsr #0xc
    orr r3, r3, r2, lsl #0x14
    str r3, [r1, #0xc]
    ldr r1, [sl]
    add r1, r1, r9
    ldr r2, [r1, #0x10]
    smull r6, r3, r2, r0
    adds r6, r6, #0x800
    adc r2, r3, #0x0
    mov r3, r6, lsr #0xc
    orr r3, r3, r2, lsl #0x14
    str r3, [r1, #0x10]
    ldr r1, [sl]
    add r1, r1, r9
    ldr r2, [r1, #0x14]
    add r9, r9, #0x1c
    smull r3, r0, r2, r0
    adds r2, r3, fp
    adc r0, r0, r4
    mov r2, r2, lsr #0xc
    orr r2, r2, r0, lsl #0x14
    str r2, [r1, #0x14]
    ldr r0, [sl, #0x8]
    sub r0, r0, #0x1
    cmp r8, r0
    blt .L_38
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
