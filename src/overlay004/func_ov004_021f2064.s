; func_ov004_021f2064 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f02b8
        .extern func_ov004_021f0754
        .extern func_ov004_021f0bd4
        .extern func_ov004_021f13a4
        .extern func_ov004_021f1ee4
        .extern func_ov004_021f8b00
        .extern func_ov004_021f8be8
        .global func_ov004_021f2064
        .arm
func_ov004_021f2064:
    stmdb sp!, {r4, lr}
    bl func_ov004_021f8b00
    bl func_ov004_021f0bd4
    mov r4, r0
    cmp r4, #0xe
    moveq r0, #0x0
    ldmeqia sp!, {r4, pc}
    bl func_ov004_021f13a4
    cmp r0, #0x0
    bne .L_38
    mov r0, #0x9
    bl func_ov004_021f8be8
    mov r0, #0x1
    ldmia sp!, {r4, pc}
.L_38:
    mov r0, r4
    bl func_ov004_021f0754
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
    bl func_ov004_021f02b8
.L_74:
    mov r0, r4
    bl func_ov004_021f1ee4
    mov r0, #0x1
    ldmia sp!, {r4, pc}
