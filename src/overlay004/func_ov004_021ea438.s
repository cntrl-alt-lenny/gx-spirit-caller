; func_ov004_021ea438 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b7c
        .extern func_ov004_021e7958
        .extern func_ov004_021e82e0
        .extern func_ov004_021e8350
        .extern func_ov004_021ea574
        .extern func_ov004_021f81a4
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .global func_ov004_021ea438
        .arm
func_ov004_021ea438:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r0, #0x2
    bne .L_30
    bl func_ov004_021f81a4
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
    bl func_ov004_021f8b84
    mov r0, #0x10
    bl func_ov004_021f8be8
    b .L_6c
.L_30:
    cmp r0, #0x3
    bne .L_54
    ldr r0, _LIT0
    mov r1, #0x2
    strb r1, [r0]
    bl func_ov004_021f8b84
    mov r0, #0x12
    bl func_ov004_021f8be8
    b .L_6c
.L_54:
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f8b84
    mov r0, #0x12
    bl func_ov004_021f8be8
.L_6c:
    mov r0, #0x0
    bl func_ov004_021e82e0
    bl func_ov004_021e8350
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b7c
_LIT1: .word func_ov004_021ea574
