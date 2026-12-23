; func_ov004_021f0218 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02044228
        .extern func_02044254
        .extern func_ov004_021f8b00
        .global func_ov004_021f0218
        .arm
func_ov004_021f0218:
    stmdb sp!, {r4, lr}
    bl func_ov004_021f8b00
    mov r4, r0
    ldrb r0, [r4, #0x40]
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    ldrb r0, [r4, #0xf6]
    cmp r0, #0x0
    bne .L_4c
    add r0, r4, #0xc8
    bl func_02044228
    cmp r0, #0x0
    bne .L_4c
    add r0, r4, #0xcc
    bl func_02044228
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
.L_4c:
    ldrb r0, [r4, #0xf5]
    cmp r0, #0x0
    bne .L_98
    add r0, r4, #0xc0
    bl func_02044228
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    add r0, r4, #0xc4
    bl func_02044228
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    add r0, r4, #0xc0
    add r1, r4, #0xf0
    bl func_02044254
    cmp r0, #0x0
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
.L_98:
    mov r0, #0x1
    ldmia sp!, {r4, pc}
