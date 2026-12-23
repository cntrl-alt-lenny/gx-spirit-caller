; func_ov004_021f83c0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .extern func_020945f4
        .extern func_02094688
        .extern func_ov004_021f84d8
        .global func_ov004_021f83c0
        .arm
func_ov004_021f83c0:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r1, _LIT0
    mov r6, r0
    ldr r0, [r1]
    mov r1, #0x0
    add r5, r0, #0x400
    mov r0, r5
    mov r2, #0xef
    bl func_020945f4
    mov r0, r6
    add r1, r5, #0x40
    mov r2, #0x20
    bl func_02094688
    ldr r0, [r6, #0x20]
    cmp r0, #0x1
    beq .L_54
    cmp r0, #0x2
    beq .L_6c
    cmp r0, #0x3
    beq .L_84
    b .L_9c
.L_54:
    ldrb r0, [r5, #0xe6]
    mov r4, #0x5
    bic r0, r0, #0x3
    orr r0, r0, #0x1
    strb r0, [r5, #0xe6]
    b .L_ac
.L_6c:
    ldrb r0, [r5, #0xe6]
    mov r4, #0xd
    bic r0, r0, #0x3
    orr r0, r0, #0x2
    strb r0, [r5, #0xe6]
    b .L_ac
.L_84:
    ldrb r0, [r5, #0xe6]
    mov r4, #0x10
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strb r0, [r5, #0xe6]
    b .L_ac
.L_9c:
    ldrb r0, [r5, #0xe6]
    mov r4, #0x0
    bic r0, r0, #0x3
    strb r0, [r5, #0xe6]
.L_ac:
    ldrb r0, [r5, #0xe6]
    add r7, r5, #0x80
    add r6, r6, #0x28
    bic r0, r0, #0xfc
    strb r0, [r5, #0xe6]
    mov r8, #0x0
.L_c4:
    mov r0, r6
    mov r1, r7
    mov r2, r4
    bl func_02094688
    add r8, r8, #0x1
    cmp r8, #0x4
    add r7, r7, #0x10
    add r6, r6, #0x20
    blt .L_c4
    mov r3, #0x2
    add r0, r5, #0xf0
    mov r1, #0x0
    mov r2, #0x4
    strb r3, [r5, #0xe7]
    bl func_020945f4
    mov r0, #0x1
    strb r0, [r5, #0xf5]
    strb r0, [r5, #0xf6]
    bl func_ov004_021f84d8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293c30
