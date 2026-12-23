; func_ov004_021e8370 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220a87c
        .extern data_ov004_02293b54
        .extern data_ov004_02293b5c
        .extern func_02093bfc
        .extern func_ov004_021e78d0
        .extern func_ov004_021e7f04
        .extern func_ov004_021e800c
        .extern func_ov004_021fd9d8
        .extern func_ov004_021fdbd8
        .extern func_ov004_021ff9a0
        .extern func_ov004_02200b60
        .global func_ov004_021e8370
        .arm
func_ov004_021e8370:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x20
    mov r4, r0
    ldr r0, _LIT0
    mov r1, #0x20
    bl func_ov004_021ff9a0
    ldr r2, _LIT1
    add r1, r0, #0x1e000
    str r0, [r2]
    str r4, [r1, #0x298]
    ldr r0, [r2]
    mov r4, #0x0
    add r0, r0, #0x1e000
    strb r4, [r0, #0x2a0]
    ldr r0, [r2]
    ldr lr, _LIT2
    add r0, r0, #0x1e000
    strb r4, [r0, #0x2a1]
    add ip, sp, #0x0
    ldmia lr!, {r0, r1, r2, r3}
    stmia ip!, {r0, r1, r2, r3}
    ldmia lr, {r0, r1, r2}
    stmia ip, {r0, r1, r2}
    ldr r0, _LIT3
    mov r1, r4
    ldr r0, [r0]
    bl func_ov004_021e7f04
    ldr r1, _LIT3
    str r0, [sp, #0x4]
    ldr r0, [r1]
    mov r1, #0x1
    bl func_ov004_021e7f04
    str r0, [sp, #0x8]
    bl func_ov004_021e78d0
    add r0, r0, #0x31
    strb r0, [sp, #0x18]
    ldr r0, _LIT1
    add r1, sp, #0x0
    ldr r0, [r0]
    bl func_ov004_021fdbd8
    bl func_ov004_021fd9d8
    cmp r0, #0x0
    bne .L_b0
    bl func_02093bfc
.L_b0:
    mov r0, #0x0
    ldr r1, _LIT4
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT1
    ldr r1, [r1]
    add r1, r1, #0x1e000
    str r0, [r1, #0x29c]
    add sp, sp, #0x20
    ldmia sp!, {r4, pc}
_LIT0: .word 0x0001e2a4
_LIT1: .word data_ov004_02293b54
_LIT2: .word data_ov004_0220a87c
_LIT3: .word data_ov004_02293b5c
_LIT4: .word func_ov004_021e800c
