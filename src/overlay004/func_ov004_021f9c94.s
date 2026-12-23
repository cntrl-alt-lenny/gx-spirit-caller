; func_ov004_021f9c94 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c40
        .extern func_02093bfc
        .extern func_ov004_021f99c0
        .extern func_ov004_021f9af8
        .extern func_ov004_021f9e50
        .global func_ov004_021f9c94
        .arm
func_ov004_021f9c94:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r1, [r0, #0x2]
    cmp r1, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r1, _LIT0
    ldr r1, [r1]
    add r1, r1, #0x1000
    ldrb r2, [r1, #0xb84]
    cmp r2, #0x0
    beq .L_48
    ldrh r0, [r0]
    add sp, sp, #0x4
    cmp r0, #0x2
    moveq r0, #0x2
    streqb r0, [r1, #0xb84]
    ldmia sp!, {pc}
.L_48:
    ldrh r2, [r0]
    cmp r2, #0x26
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldrh r2, [r0, #0x8]
    cmp r2, #0x4
    beq .L_90
    cmp r2, #0x5
    bne .L_9c
    ldrb r1, [r1, #0xb86]
    cmp r1, #0x0
    beq .L_80
    bl func_ov004_021f99c0
    b .L_84
.L_80:
    bl func_ov004_021f9af8
.L_84:
    bl func_ov004_021f9e50
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_90:
    bl func_ov004_021f9e50
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_9c:
    bl func_02093bfc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c40
