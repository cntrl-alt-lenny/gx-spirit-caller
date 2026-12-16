; func_ov000_021b3ebc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_0208bf3c
        .extern func_ov000_021b3ac0
        .global func_ov000_021b3ebc
        .arm
func_ov000_021b3ebc:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x28
    str r0, [sp]
    mov sl, r1
    mov r4, #0x0
    mov r9, r2
    ldr r1, [sp]
    add r0, sp, #0x1c
    mov fp, r3
    mov r2, r4
    bl func_ov000_021b3ac0
    add r0, sl, fp
    mov r0, r0, lsl #0x10
    cmp r9, r0, asr #0x10
    mov sl, r0, asr #0x10
    ldr r5, [sp, #0x1c]
    ldr r6, [sp, #0x20]
    ble .L_dc
.L_48:
    ldr r1, [sp]
    add r0, sp, #0x10
    mov r2, sl
    bl func_ov000_021b3ac0
    ldr r7, [sp, #0x10]
    ldr r8, [sp, #0x14]
    mov r2, r7
    sub r3, r6, r8
    sub r5, r5, r2
    smull r1, r0, r3, r3
    smull r3, r2, r5, r5
    ldr r5, [sp, #0x18]
    rsb r6, r5, #0x0
    smull ip, r5, r6, r6
    adds r6, ip, #0x800
    adc ip, r5, #0x0
    mov r5, r6, lsr #0xc
    adds r6, r3, #0x800
    adc r3, r2, #0x0
    mov r2, r6, lsr #0xc
    orr r2, r2, r3, lsl #0x14
    adds r3, r1, #0x800
    adc r0, r0, #0x0
    mov r1, r3, lsr #0xc
    orr r1, r1, r0, lsl #0x14
    orr r5, r5, ip, lsl #0x14
    add r0, r2, r1
    add r0, r5, r0
    bl func_0208bf3c
    add r4, r4, r0
    add r0, sl, fp
    mov r0, r0, lsl #0x10
    mov r5, r7
    mov r6, r8
    cmp r9, r0, asr #0x10
    mov sl, r0, asr #0x10
    bgt .L_48
.L_dc:
    ldr r1, [sp]
    add r0, sp, #0x4
    mov r2, r9
    bl func_ov000_021b3ac0
    ldr r0, [sp, #0xc]
    ldr r1, [sp, #0x4]
    rsb r3, r0, #0x0
    sub r5, r5, r1
    smull r1, r0, r3, r3
    ldr r2, [sp, #0x8]
    adds r3, r1, #0x800
    sub r2, r6, r2
    smull r1, r6, r5, r5
    adc r0, r0, #0x0
    adds r7, r1, #0x800
    mov r1, r3, lsr #0xc
    smull r5, r3, r2, r2
    adc r6, r6, #0x0
    adds r5, r5, #0x800
    mov r7, r7, lsr #0xc
    adc r2, r3, #0x0
    mov r3, r5, lsr #0xc
    orr r7, r7, r6, lsl #0x14
    orr r3, r3, r2, lsl #0x14
    orr r1, r1, r0, lsl #0x14
    add r0, r7, r3
    add r0, r1, r0
    bl func_0208bf3c
    add r0, r4, r0
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
