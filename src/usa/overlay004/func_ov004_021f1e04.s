; func_ov004_021f1e04 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021f0058
        .extern func_ov004_021f04f4
        .extern func_ov004_021f0974
        .extern func_ov004_021f1144
        .extern func_ov004_021f1c84
        .extern func_ov004_021f88a0
        .extern func_ov004_021f8988
        .global func_ov004_021f1e04
        .arm
func_ov004_021f1e04:
    stmdb sp!, {r4, lr}
    bl func_ov004_021f88a0
    bl func_ov004_021f0974
    mov r4, r0
    cmp r4, #0xe
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    bl func_ov004_021f1144
    cmp r0, #0x0
    bne .L_38
    mov r0, #0x9
    bl func_ov004_021f8988
    mov r0, #0x1
    ldmia sp!, {r4, pc}
.L_38:
    mov r0, r4
    bl func_ov004_021f04f4
    cmp r4, #0x8
    addls pc, pc, r4, lsl #0x2
    b .L_74
    b .L_74
    b .L_74
    b .L_70
    b .L_70
    b .L_74
    b .L_74
    b .L_74
    b .L_70
    b .L_70
.L_70:
    bl func_ov004_021f0058
.L_74:
    mov r0, r4
    bl func_ov004_021f1c84
    mov r0, #0x1
    ldmia sp!, {r4, pc}
