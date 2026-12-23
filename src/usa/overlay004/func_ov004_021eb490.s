; func_ov004_021eb490 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293930
        .extern data_ov004_02293934
        .extern func_ov004_021e35dc
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021e80e4
        .extern func_ov004_021ea130
        .extern func_ov004_021ea4c4
        .extern func_ov004_021eb438
        .extern func_ov004_021fed98
        .extern func_ov004_021ff5d4
        .global func_ov004_021eb490
        .arm
func_ov004_021eb490:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_28
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_38
.L_28:
    bl func_ov004_021e80e4
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
.L_38:
    mov r0, #0x0
    bl func_ov004_021fed98
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff5d4
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_6c
    bl func_ov004_021e35dc
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
.L_6c:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_98
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_c4
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_c4:
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293930
_LIT1: .word data_ov004_02293934
_LIT2: .word func_ov004_021eb438
_LIT3: .word func_ov004_021ea130
_LIT4: .word func_ov004_021ea4c4
