; func_ov000_021b3c78 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_0208bfa8
        .extern func_0208c428
        .global func_ov000_021b3c78
        .arm
func_ov000_021b3c78:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    mov r3, #0x1c
    add r7, r2, #0x1
    mul r4, r2, r3
    mul r5, r7, r3
    mov r6, r1
    ldr r1, [r6]
    mov r7, r0
    add r0, r1, r5
    add r2, sp, #0x0
    add r1, r1, r4
    bl func_0208c428
    ldr r0, [r6]
    ldr r2, [sp]
    add r0, r0, r4
    ldr r1, [r0, #0x18]
    add r0, r2, r2, lsl #0x1
    bl func_0208bfa8
    str r0, [sp]
    ldr r0, [r6]
    ldr r2, [sp, #0x4]
    add r1, r0, r4
    ldr r1, [r1, #0x18]
    add r0, r2, r2, lsl #0x1
    bl func_0208bfa8
    str r0, [sp, #0x4]
    ldr r1, [r6]
    ldr r0, [sp, #0x8]
    add r1, r1, r4
    ldr r1, [r1, #0x18]
    add r0, r0, r0, lsl #0x1
    bl func_0208bfa8
    str r0, [sp, #0x8]
    ldr r1, [r6]
    add r0, sp, #0x0
    add r1, r1, r5
    add r1, r1, #0xc
    mov r2, r0
    bl func_0208c428
    ldr r2, [sp]
    mov r0, #0x800
    mov r1, r2, asr #0x1f
    mov r1, r1, lsl #0xb
    orr r1, r1, r2, lsr #0x15
    adds r2, r0, r2, lsl #0xb
    adc r1, r1, #0x0
    mov r2, r2, lsr #0xc
    orr r2, r2, r1, lsl #0x14
    ldr r3, [sp, #0x4]
    str r2, [sp]
    mov r2, r3, asr #0x1f
    mov r2, r2, lsl #0xb
    orr r2, r2, r3, lsr #0x15
    adds r3, r0, r3, lsl #0xb
    ldr r1, [sp, #0x8]
    adc r2, r2, #0x0
    mov r3, r3, lsr #0xc
    orr r3, r3, r2, lsl #0x14
    adds r0, r0, r1, lsl #0xb
    mov r2, r0, lsr #0xc
    mov r0, r1, asr #0x1f
    mov r0, r0, lsl #0xb
    orr r0, r0, r1, lsr #0x15
    adc r0, r0, #0x0
    orr r2, r2, r0, lsl #0x14
    str r3, [sp, #0x4]
    str r2, [sp, #0x8]
    add r0, sp, #0x0
    ldmia r0, {r0, r1, r2}
    stmia r7, {r0, r1, r2}
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
