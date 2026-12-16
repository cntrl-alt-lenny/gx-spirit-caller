; func_ov000_021b3544 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_02005dac
        .extern func_0201e954
        .extern func_0209448c
        .extern func_ov000_021b342c
        .extern func_ov000_021b3474
        .global func_ov000_021b3544
        .arm
func_ov000_021b3544:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x14
    mov sl, r0
    ldr r1, [sl, #0x1c]
    mov r1, r1, lsl #0x1e
    movs r1, r1, lsr #0x1f
    beq .L_20
    bl func_ov000_021b3474
.L_20:
    ldr r0, [sl, #0x1c]
    mov r0, r0, lsl #0x1f
    movs r0, r0, lsr #0x1f
    addeq sp, sp, #0x14
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    ldr r0, [sl, #0x18]
    bl func_0201e954
    str r0, [sp]
    ldr r3, [sp]
    add r1, sp, #0x10
    add r3, r3, #0x5
    str r3, [sp, #0x8]
    ldr r3, [sl, #0x10]
    add r2, sp, #0xc
    mov r0, sl
    str r3, [sp, #0x4]
    bl func_ov000_021b342c
    ldr r0, [sp, #0xc]
    mov r6, #0x0
    cmp r0, #0x0
    addle sp, sp, #0x14
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    mov fp, r6
.L_7c:
    ldr r0, [sp, #0x10]
    mov r7, #0x0
    mov r0, r0, asr #0x2
    cmp r0, #0x0
    ble .L_190
    mov r4, #0x400
    mov r8, r7
    mov r9, r7
    rsb r4, r4, #0x0
.L_a0:
    ldr r1, [sl, #0x1c]
    ldr r0, [sl, #0x18]
    mov r1, r1, lsl #0x2
    mov r1, r1, lsr #0x1a
    bl func_02005dac
    mov r5, r0
    mov r0, #0x0
    mov r1, r5
    mov r2, #0x8
    bl func_0209448c
    ldr r2, [r5]
    ldr r0, _LIT0
    ldr r1, [sl]
    and r2, r2, r0
    add r0, r8, r1, asr #0xc
    mov r0, r0, lsl #0x17
    orr r0, r2, r0, lsr #0x7
    str r0, [r5]
    bic r1, r0, #0xff
    ldr r0, [sl, #0x4]
    add r7, r7, #0x1
    add r0, fp, r0, asr #0xc
    and r0, r0, #0xff
    orr r0, r1, r0
    bic r1, r0, #0x2000
    orr r0, r1, #0x4000
    orr r0, r0, #0x40000000
    str r0, [r5]
    ldr r0, [sl, #0x20]
    ldr r1, [r5, #0x4]
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1c
    bic r1, r1, #0xf000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #0x10
    str r0, [r5, #0x4]
    ldr r1, [sp, #0x10]
    and r0, r0, r4
    mla r2, r1, r6, r9
    ldr r1, [sp]
    add r8, r8, #0x20
    mov r3, r2, asr r1
    ldr r2, [sp, #0x4]
    ldr r1, [sp, #0x8]
    add r9, r9, #0x4
    add r1, r3, r2, lsr r1
    and r1, r1, r4, lsr #0x16
    orr r0, r0, r1
    str r0, [r5, #0x4]
    ldr r0, [sl, #0x20]
    ldr r1, [r5]
    mov r0, r0, lsl #0x12
    mov r0, r0, lsr #0x1e
    bic r1, r1, #0xc00
    mov r0, r0, lsl #0x1e
    orr r0, r1, r0, lsr #0x14
    str r0, [r5]
    ldr r0, [sp, #0x10]
    cmp r7, r0, asr #0x2
    blt .L_a0
.L_190:
    ldr r0, [sp, #0xc]
    add r6, r6, #0x1
    cmp r6, r0
    add fp, fp, #0x8
    blt .L_7c
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word 0xfe00ffff
