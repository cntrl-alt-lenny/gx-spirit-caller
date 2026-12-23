; func_ov004_021f4620 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220ac88
        .extern data_ov004_02293990
        .extern data_ov004_02293994
        .extern func_0208fe34
        .extern func_ov004_021e343c
        .extern func_ov004_021e35dc
        .extern func_ov004_021e38fc
        .extern func_ov004_021e39a4
        .extern func_ov004_021e76f4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021e8d3c
        .extern func_ov004_021eff30
        .extern func_ov004_021f2488
        .extern func_ov004_021f5600
        .extern func_ov004_021f6758
        .extern func_ov004_021f88a0
        .extern func_ov004_021f8b10
        .extern func_ov004_021fdad8
        .extern func_ov004_021fe224
        .extern func_ov004_021feac4
        .extern func_ov004_021ff5d4
        .extern func_ov004_021ff6cc
        .global func_ov004_021f4620
        .arm
func_ov004_021f4620:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    bl func_ov004_021f8b10
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    bl func_ov004_021e343c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    ldr r4, _LIT0
    mov r5, #0x0
.L_58:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x4]
    cmp r0, #0x0
    beq .L_70
    bl func_ov004_021fe224
.L_70:
    add r5, r5, #0x1
    cmp r5, #0x3
    bcc .L_58
    ldr r4, _LIT0
    mov r5, #0x0
.L_84:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x10]
    cmp r0, #0x0
    beq .L_9c
    bl func_ov004_021fe224
.L_9c:
    add r5, r5, #0x1
    cmp r5, #0x3
    bcc .L_84
    bl func_ov004_021e39a4
    bl func_ov004_021e35dc
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0]
    bl func_ov004_021fdad8
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e38fc
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
    mov r0, #0x0
    mov r1, #0x14
    bl func_ov004_021ff5d4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1d]
    cmp r0, #0x2
    bne .L_110
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7730
    ldr r0, _LIT3
    bl func_ov004_021e7744
    b .L_190
.L_110:
    ldr r0, _LIT4
    ldrb r0, [r0]
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_190
    b .L_134
    b .L_134
    b .L_134
    b .L_17c
.L_134:
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7730
    bl func_ov004_021f88a0
    ldrb r0, [r0, #0xe7]
    cmp r0, #0xff
    bne .L_15c
    ldr r0, _LIT5
    bl func_ov004_021e7744
    b .L_190
.L_15c:
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e76f4
    mov r0, #0x0
    bl func_ov004_021eff30
    ldr r0, _LIT6
    bl func_ov004_021e7744
    b .L_190
.L_17c:
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT7
    bl func_ov004_021e7744
.L_190:
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293994
_LIT1: .word data_ov004_0220ac88
_LIT2: .word func_0208fe34
_LIT3: .word func_ov004_021e8d3c
_LIT4: .word data_ov004_02293990
_LIT5: .word func_ov004_021f5600
_LIT6: .word func_ov004_021f2488
_LIT7: .word func_ov004_021f6758
