; func_ov004_0220091c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a8c
        .extern func_ov004_021fe6b4
        .extern func_ov004_022007f4
        .global func_ov004_0220091c
        .arm
func_ov004_0220091c:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    ldr r7, _LIT0
    mov r6, r0
    ldr r0, [r7]
    mov r4, r6, lsl #0x6
    add r2, r0, r6, lsl #0x6
    ldrb r1, [r2, #0x38]
    cmp r1, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, r6, r7, pc}
    ldr r5, [r2, #0x10]
    add r1, r2, #0x20
    cmp r5, r1
    beq .L_64
.L_3c:
    ldr r1, [r5, #0xc]
    ldr r2, [r5, #0x8]
    mov r0, r5
    blx r2
    ldr r0, [r7]
    ldr r5, [r5, #0x4]
    add r1, r0, r4
    add r1, r1, #0x20
    cmp r5, r1
    bne .L_3c
.L_64:
    add r1, r0, r6, lsl #0x6
    ldr r1, [r1, #0x34]
    mov r4, r6, lsl #0x6
    cmp r1, #0x0
    mov r5, #0x0
    addle sp, sp, #0x4
    ldmleia sp!, {r4, r5, r6, r7, pc}
    ldr r7, _LIT0
.L_84:
    add r0, r4, r0
    ldr r0, [r0, #0x4]
    bl func_ov004_021fe6b4
    movs r1, r0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, r6, r7, pc}
    mov r0, r6
    bl func_ov004_022007f4
    ldr r0, [r7]
    add r5, r5, #0x1
    add r1, r4, r0
    ldr r1, [r1, #0x34]
    cmp r5, r1
    blt .L_84
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293a8c
