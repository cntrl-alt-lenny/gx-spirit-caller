; func_ov004_021ec6f8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_ov004_021eca50
        .extern func_ov004_021f8988
        .extern func_ov004_02200900
        .global func_ov004_021ec6f8
        .arm
func_ov004_021ec6f8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r2, [r1]
    ldrh r1, [r0]
    ldrh r0, [r2, #0x40]
    cmp r1, r0
    beq .L_30
    ldrb r0, [r2, #0x51]
    cmp r0, #0x4
    bhi .L_60
.L_30:
    ldrb r0, [r2, #0x59]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x59]
    ldmia sp!, {pc}
.L_60:
    mov r0, #0x13
    bl func_ov004_021f8988
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x38]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293954
_LIT1: .word data_ov004_02293950
_LIT2: .word func_ov004_021eca50
