; func_ov000_021b3ac0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_0208bfa8
        .extern func_ov000_021b3838
        .global func_ov000_021b3ac0
        .arm
func_ov000_021b3ac0:
    stmdb sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x20
    mov r5, r1
    ldr r1, [r5, #0x4]
    mov r3, #0x0
    smull r1, r4, r2, r1
    adds r2, r1, #0x800
    ldr r1, [r5]
    adc r4, r4, #0x0
    mov r2, r2, lsr #0xc
    mov r6, r0
    mov r7, r3
    mov ip, r3
    mov lr, r1
    orr r2, r2, r4, lsl #0x14
    b .L_58
.L_40:
    add r0, r1, ip
    ldr r0, [r0, #0x18]
    add ip, ip, #0x1c
    add r3, r3, r0
    add lr, lr, #0x1c
    add r7, r7, #0x1
.L_58:
    ldr r0, [lr, #0x18]
    add r0, r3, r0
    cmp r0, r2
    cmplt r7, #0x64
    blt .L_40
    mov r0, #0x1c
    mul r4, r7, r0
    add r0, r1, r4
    ldr r1, [r0, #0x18]
    sub r0, r2, r3
    bl func_0208bfa8
    ldr r1, [r5]
    add r2, r7, #0x1
    add r1, r1, r4
    ldr r7, [r1, #0xc]
    ldr r3, [r1, #0x18]
    mov r1, #0x1c
    smull ip, r3, r7, r3
    adds r7, ip, #0x800
    adc r3, r3, #0x0
    mov r7, r7, lsr #0xc
    orr r7, r7, r3, lsl #0x14
    str r7, [sp, #0x14]
    ldr r7, [r5]
    mul r3, r2, r1
    add r1, r7, r4
    ldr r7, [r1, #0x10]
    ldr r2, [r1, #0x18]
    add r1, sp, #0x8
    smull ip, r2, r7, r2
    adds r7, ip, #0x800
    adc r2, r2, #0x0
    mov r7, r7, lsr #0xc
    orr r7, r7, r2, lsl #0x14
    str r7, [sp, #0x18]
    ldr r7, [r5]
    add r2, sp, #0x14
    add r7, r7, r4
    ldr ip, [r7, #0x14]
    ldr r7, [r7, #0x18]
    smull lr, r7, ip, r7
    adds ip, lr, #0x800
    adc r7, r7, #0x0
    mov ip, ip, lsr #0xc
    orr ip, ip, r7, lsl #0x14
    str ip, [sp, #0x1c]
    ldr lr, [r5]
    add r7, lr, r3
    ldr ip, [r7, #0xc]
    add r7, lr, r4
    ldr r7, [r7, #0x18]
    smull lr, r7, ip, r7
    adds ip, lr, #0x800
    adc r7, r7, #0x0
    mov ip, ip, lsr #0xc
    orr ip, ip, r7, lsl #0x14
    str ip, [sp, #0x8]
    ldr lr, [r5]
    add r7, lr, r3
    ldr ip, [r7, #0x10]
    add r7, lr, r4
    ldr r7, [r7, #0x18]
    smull lr, r7, ip, r7
    adds ip, lr, #0x800
    adc r7, r7, #0x0
    mov ip, ip, lsr #0xc
    orr ip, ip, r7, lsl #0x14
    str ip, [sp, #0xc]
    ldr lr, [r5]
    add r7, lr, r3
    ldr ip, [r7, #0x14]
    add r7, lr, r4
    ldr r7, [r7, #0x18]
    smull lr, r7, ip, r7
    adds ip, lr, #0x800
    adc r7, r7, #0x0
    mov ip, ip, lsr #0xc
    orr ip, ip, r7, lsl #0x14
    str ip, [sp, #0x10]
    ldr r5, [r5]
    str r1, [sp]
    str r0, [sp, #0x4]
    add r1, r5, r4
    add r3, r5, r3
    mov r0, r6
    bl func_ov000_021b3838
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
