; func_ov004_021f13a4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f8b00
        .global func_ov004_021f13a4
        .arm
func_ov004_021f13a4:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021f8b00
    cmp r4, #0xa
    mov r1, #0x1
    addls pc, pc, r4, lsl #0x2
    b .L_8c
    b .L_58
    b .L_58
    b .L_8c
    b .L_8c
    b .L_70
    b .L_70
    b .L_70
    b .L_48
    b .L_8c
    b .L_80
    b .L_80
.L_48:
    ldrb r0, [r0, #0xf5]
    cmp r0, #0x0
    moveq r1, #0x0
    b .L_8c
.L_58:
    ldrb r0, [r0, #0xe7]
    add r0, r0, #0xff
    and r0, r0, #0xff
    cmp r0, #0x1
    movls r1, #0x0
    b .L_8c
.L_70:
    ldrb r0, [r0, #0xf5]
    cmp r0, #0x0
    movne r1, #0x0
    b .L_8c
.L_80:
    ldrb r0, [r0, #0xf6]
    cmp r0, #0x0
    movne r1, #0x0
.L_8c:
    mov r0, r1
    ldmia sp!, {r4, pc}
