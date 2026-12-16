; func_ov000_021b1930 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_02102c64
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c40
        .extern func_02037208
        .global func_ov000_021b1930
        .arm
func_ov000_021b1930:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, lr}
    ldr r0, _LIT0
    ldr r4, _LIT1
    ldr r1, [r0, #0xfc0]
    mov r0, r1, lsl #0xe
    mov r1, r1, lsl #0x16
    mov r0, r0, lsr #0x18
    cmp r0, #0x1
    mov r5, r1, lsr #0x16
    beq .L_34
    cmp r0, #0x2
    beq .L_c8
    b .L_154
.L_34:
    cmp r5, #0x0
    subne r5, r5, #0x1
    bne .L_154
    ldr r5, _LIT2
    mov lr, #0xc4
    ldr r1, [r5]
    ldmib r5, {r0, r9}
    umull r6, r3, r9, r1
    mla r3, r9, r0, r3
    ldr r8, [r5, #0xc]
    ldr r2, [r5, #0x10]
    mla r3, r8, r1, r3
    adds ip, r2, r6
    ldr r1, [r5, #0x14]
    umull r7, r6, r9, ip
    adc r3, r1, r3
    mla r6, r9, r3, r6
    mla r6, r8, ip, r6
    adds r2, r2, r7
    mov r0, #0x0
    str ip, [r5]
    mov r7, r0, lsl #0x1
    stmia r5, {r2, r3}
    adc r6, r1, r6
    orr r7, r7, r3, lsr #0x1f
    umull r1, r3, r6, lr
    mov r2, r0
    mla r3, r6, r2, r3
    mla r3, r0, lr, r3
    mov r1, #0x3c
    str r6, [r5, #0x4]
    add r5, r3, r1, lsl r7
    add r0, r7, #0xc1
    sub r1, lr, #0xc5
    mov r3, #0x1
    bl func_02037208
    b .L_154
.L_c8:
    cmp r5, #0x0
    subne r5, r5, #0x1
    bne .L_154
    ldr r5, _LIT2
    mov lr, #0x81
    ldr r1, [r5]
    ldmib r5, {r0, r9}
    umull r6, r3, r9, r1
    mla r3, r9, r0, r3
    ldr r8, [r5, #0xc]
    ldr r2, [r5, #0x10]
    mla r3, r8, r1, r3
    adds ip, r2, r6
    ldr r1, [r5, #0x14]
    umull r7, r6, r9, ip
    adc r3, r1, r3
    mla r6, r9, r3, r6
    mla r6, r8, ip, r6
    adds r2, r2, r7
    mov r0, #0x0
    str ip, [r5]
    adc r6, r1, r6
    stmia r5, {r2, r3}
    umull r1, ip, r6, lr
    mov r2, r0
    mla ip, r6, r2, ip
    mov r7, r0, lsl #0x1
    orr r7, r7, r3, lsr #0x1f
    mla ip, r0, lr, ip
    str r6, [r5, #0x4]
    add r0, r7, #0xc4
    sub r1, lr, #0x82
    mov r3, #0x1
    add r5, ip, #0x80
    bl func_02037208
.L_154:
    add r1, r4, #0x1000
    mov r0, #0x400
    rsb r0, r0, #0x0
    ldr r3, [r1, #0xf74]
    and r2, r5, r0, lsr #0x16
    and r0, r3, r0
    orr r0, r0, r2
    str r0, [r1, #0xf74]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov000_021c8c40
_LIT1: .word data_ov000_021c7c8c
_LIT2: .word data_02102c64
