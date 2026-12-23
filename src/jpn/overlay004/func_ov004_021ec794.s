; func_ov004_021ec794 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_ov004_021ecaf0
        .extern func_ov004_021f8988
        .extern func_ov004_02200900
        .global func_ov004_021ec794
        .arm
func_ov004_021ec794:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrh r0, [r0]
    cmp r0, #0x0
    bne .L_50
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x59]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT1
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x59]
    ldmia sp!, {pc}
.L_50:
    mov r0, #0x13
    bl func_ov004_021f8988
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT1
    ldr r1, [r1]
    str r0, [r1, #0x38]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293950
_LIT1: .word data_ov004_02293954
_LIT2: .word func_ov004_021ecaf0
