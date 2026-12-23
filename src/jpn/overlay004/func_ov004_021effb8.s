; func_ov004_021effb8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_020441d8
        .extern func_02044204
        .extern func_ov004_021f88a0
        .global func_ov004_021effb8
        .arm
func_ov004_021effb8:
    stmdb sp!, {r4, lr}
    bl func_ov004_021f88a0
    mov r4, r0
    ldrb r0, [r4, #0x40]
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    ldrb r0, [r4, #0xf6]
    cmp r0, #0x0
    bne .L_4c
    add r0, r4, #0xc8
    bl func_020441d8
    cmp r0, #0x0
    bne .L_4c
    add r0, r4, #0xcc
    bl func_020441d8
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
.L_4c:
    ldrb r0, [r4, #0xf5]
    cmp r0, #0x0
    bne .L_98
    add r0, r4, #0xc0
    bl func_020441d8
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    add r0, r4, #0xc4
    bl func_020441d8
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    add r0, r4, #0xc0
    add r1, r4, #0xf0
    bl func_02044204
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
.L_98:
    mov r0, #0x1
    ldmia sp!, {r4, pc}
