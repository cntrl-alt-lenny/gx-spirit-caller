; func_ov004_021f59a8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern Copy32
        .extern data_ov004_02209608
        .extern func_0203cabc
        .extern func_0203cce8
        .extern func_02093b08
        .extern func_ov004_021e76cc
        .extern func_ov004_021f5754
        .extern func_ov004_021f88a0
        .extern func_ov004_02200900
        .global func_ov004_021f59a8
        .arm
func_ov004_021f59a8:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x10
    bl func_ov004_021f88a0
    mov r4, r0
    ldr r0, _LIT0
    add r1, sp, #0x4
    mov r2, #0xc
    bl Copy32
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e76cc
    ldr r0, [sp]
    cmp r0, #0x2
    moveq r0, #0x4
    streqb r0, [sp, #0xe]
    ldrneb r0, [r4, #0xf4]
    addne r0, r0, #0x1
    strneb r0, [sp, #0xe]
    add r0, sp, #0x4
    bl func_0203cce8
    cmp r0, #0x0
    bne .L_5c
    bl func_02093b08
.L_5c:
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_74
    ldrb r0, [r4, #0xf4]
    mov r1, r4
    bl func_0203cabc
.L_74:
    mov r0, #0x0
    ldr r1, _LIT1
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    add sp, sp, #0x10
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02209608
_LIT1: .word func_ov004_021f5754
