; func_ov004_021eb874 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b94
        .extern func_ov004_021e7958
        .extern func_ov004_021e82e0
        .extern func_ov004_021eb804
        .extern func_ov004_021eb86c
        .extern func_ov004_021eb870
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa838
        .extern func_ov004_021fa84c
        .global func_ov004_021eb874
        .arm
func_ov004_021eb874:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eb870
    bl func_ov004_021eb86c
    bl func_ov004_021fa838
    cmp r0, #0x0
    beq .L_2c
    cmp r0, #0x1
    beq .L_44
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_2c:
    ldr r1, _LIT0
    mov r2, #0x0
    mov r0, #0x7
    strb r2, [r1]
    bl func_ov004_021f8be8
    b .L_58
.L_44:
    ldr r1, _LIT0
    mov r2, #0x1
    mov r0, #0xe
    strb r2, [r1]
    bl func_ov004_021f8be8
.L_58:
    mov r0, #0x0
    bl func_ov004_021e82e0
    bl func_ov004_021fa84c
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b94
_LIT1: .word func_ov004_021eb804
