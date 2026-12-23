; func_ov004_021eb6a4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b90
        .extern data_ov004_02293b94
        .extern func_ov004_021e37f0
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021e82f8
        .extern func_ov004_021ea344
        .extern func_ov004_021ea6d8
        .extern func_ov004_021eb64c
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .global func_ov004_021eb6a4
        .arm
func_ov004_021eb6a4:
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
    bl func_ov004_021e82f8
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
.L_38:
    mov r0, #0x0
    bl func_ov004_021feff8
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_6c
    bl func_ov004_021e37f0
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
.L_6c:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_98
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_c4
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    ldr r0, _LIT3
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_c4:
    ldr r0, _LIT4
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b90
_LIT1: .word data_ov004_02293b94
_LIT2: .word func_ov004_021eb64c
_LIT3: .word func_ov004_021ea344
_LIT4: .word func_ov004_021ea6d8
