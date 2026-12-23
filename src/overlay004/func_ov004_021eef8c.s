; func_ov004_021eef8c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bbc
        .extern func_ov004_021e7958
        .extern func_ov004_021eeed8
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa838
        .extern func_ov004_021fa84c
        .global func_ov004_021eef8c
        .arm
func_ov004_021eef8c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa838
    ldr r1, _LIT0
    ldr r2, [r1]
    strb r0, [r2, #0x15]
    ldr r0, [r1]
    ldrb r0, [r0, #0x15]
    cmp r0, #0x0
    beq .L_38
    cmp r0, #0x1
    beq .L_44
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_38:
    mov r0, #0x7
    bl func_ov004_021f8be8
    b .L_4c
.L_44:
    mov r0, #0xe
    bl func_ov004_021f8be8
.L_4c:
    bl func_ov004_021fa84c
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bbc
_LIT1: .word func_ov004_021eeed8
