; func_ov004_021ea224 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229391c
        .extern func_ov004_021e7744
        .extern func_ov004_021e80cc
        .extern func_ov004_021e813c
        .extern func_ov004_021ea360
        .extern func_ov004_021f7f44
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .global func_ov004_021ea224
        .arm
func_ov004_021ea224:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r0, #0x2
    bne .L_30
    bl func_ov004_021f7f44
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
    bl func_ov004_021f8924
    mov r0, #0x10
    bl func_ov004_021f8988
    b .L_6c
.L_30:
    cmp r0, #0x3
    bne .L_54
    ldr r0, _LIT0
    mov r1, #0x2
    strb r1, [r0]
    bl func_ov004_021f8924
    mov r0, #0x12
    bl func_ov004_021f8988
    b .L_6c
.L_54:
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f8924
    mov r0, #0x12
    bl func_ov004_021f8988
.L_6c:
    mov r0, #0x0
    bl func_ov004_021e80cc
    bl func_ov004_021e813c
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229391c
_LIT1: .word func_ov004_021ea360
