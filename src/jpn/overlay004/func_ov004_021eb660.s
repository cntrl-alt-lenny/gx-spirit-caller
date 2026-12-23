; func_ov004_021eb660 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293934
        .extern func_ov004_021e7744
        .extern func_ov004_021e80cc
        .extern func_ov004_021eb5f0
        .extern func_ov004_021eb658
        .extern func_ov004_021eb65c
        .extern func_ov004_021f8988
        .extern func_ov004_021fa5d8
        .extern func_ov004_021fa5ec
        .global func_ov004_021eb660
        .arm
func_ov004_021eb660:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eb65c
    bl func_ov004_021eb658
    bl func_ov004_021fa5d8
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
    bl func_ov004_021f8988
    b .L_58
.L_44:
    ldr r1, _LIT0
    mov r2, #0x1
    mov r0, #0xe
    strb r2, [r1]
    bl func_ov004_021f8988
.L_58:
    mov r0, #0x0
    bl func_ov004_021e80cc
    bl func_ov004_021fa5ec
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293934
_LIT1: .word func_ov004_021eb5f0
