; func_ov004_021ee0d0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293958
        .extern func_ov004_021e7744
        .extern func_ov004_021ee020
        .extern func_ov004_021f8988
        .extern func_ov004_021fa5d8
        .extern func_ov004_021fa5ec
        .global func_ov004_021ee0d0
        .arm
func_ov004_021ee0d0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa5d8
    ldr r1, _LIT0
    ldr r2, [r1]
    strb r0, [r2, #0x2a]
    ldr r0, [r1]
    ldrb r0, [r0, #0x2a]
    cmp r0, #0x0
    beq .L_38
    cmp r0, #0x1
    beq .L_44
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_38:
    mov r0, #0x7
    bl func_ov004_021f8988
    b .L_4c
.L_44:
    mov r0, #0xe
    bl func_ov004_021f8988
.L_4c:
    bl func_ov004_021fa5ec
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293958
_LIT1: .word func_ov004_021ee020
