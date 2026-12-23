; func_ov004_021f84d8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .extern func_02044328
        .extern func_020945f4
        .extern func_02094688
        .extern func_ov004_021f8034
        .global func_ov004_021f84d8
        .arm
func_ov004_021f84d8:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r2, #0x78
    ldr r1, [r0]
    add r5, r1, #0x400
    ldrb r0, [r5, #0xf4]
    mov ip, r5
    add r4, r1, r0, lsl #0x8
    mov r3, r4
.L_28:
    ldrb r1, [ip], #0x1
    ldrb r0, [ip], #0x1
    subs r2, r2, #0x1
    strb r1, [r3], #0x1
    strb r0, [r3], #0x1
    bne .L_28
    ldrb r0, [r5, #0xf5]
    cmp r0, #0x0
    beq .L_78
    add r0, r4, #0xc0
    mov r1, #0x0
    mov r2, #0x4
    bl func_020945f4
    add r0, r4, #0xc4
    mov r1, #0x0
    mov r2, #0x4
    bl func_020945f4
    mov r0, #0x0
    strb r0, [r4, #0xd0]
    b .L_a4
.L_78:
    add r0, r5, #0xc0
    add r1, r4, #0xc0
    mov r2, #0x4
    bl func_02094688
    add r0, r5, #0xc4
    add r1, r4, #0xc4
    mov r2, #0x4
    bl func_02094688
    add r0, r5, #0xf0
    bl func_02044328
    strb r0, [r4, #0xd0]
.L_a4:
    ldrb r0, [r5, #0xf6]
    cmp r0, #0x0
    beq .L_c4
    add r0, r4, #0xc8
    mov r1, #0x0
    mov r2, #0x8
    bl func_020945f4
    b .L_d4
.L_c4:
    add r0, r5, #0xc8
    add r1, r4, #0xc8
    mov r2, #0x8
    bl func_02094688
.L_d4:
    ldrb r0, [r5, #0xf4]
    bl func_ov004_021f8034
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293c30
