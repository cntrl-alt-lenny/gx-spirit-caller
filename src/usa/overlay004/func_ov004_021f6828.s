; func_ov004_021f6828 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939b8
        .extern func_ov004_021e7744
        .extern func_ov004_021f67b0
        .extern func_ov004_021f8988
        .extern func_ov004_021fa5d8
        .extern func_ov004_021fa5ec
        .global func_ov004_021f6828
        .arm
func_ov004_021f6828:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa5d8
    cmp r0, #0x0
    beq .L_38
    cmp r0, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r1, _LIT0
    mov r2, #0x3
    mov r0, #0x6
    strb r2, [r1]
    bl func_ov004_021f8988
    b .L_4c
.L_38:
    ldr r1, _LIT0
    mov r2, #0x1
    mov r0, #0x7
    strb r2, [r1]
    bl func_ov004_021f8988
.L_4c:
    bl func_ov004_021fa5ec
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939b8
_LIT1: .word func_ov004_021f67b0
