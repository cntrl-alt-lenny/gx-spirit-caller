; func_ov004_021edf74 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bac
        .extern data_ov004_02293bb0
        .extern data_ov004_02293bb4
        .extern func_ov004_021e3834
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3e48
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7958
        .extern func_ov004_021ecbe4
        .extern func_ov004_021ecc38
        .extern func_ov004_021ed0f0
        .extern func_ov004_021edb88
        .extern func_ov004_021edbe4
        .extern func_ov004_021edd68
        .extern func_ov004_021ede14
        .extern func_ov004_021f7cd8
        .extern func_ov004_021ff18c
        .extern func_ov004_021ff97c
        .extern func_ov004_02200b60
        .global func_ov004_021edf74
        .arm
func_ov004_021edf74:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x5c
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r2, _LIT0
    mov r1, #0x0
    str r0, [r2]
    add r0, sp, #0x0
    bl func_ov004_021e78e0
    ldr r0, [sp]
    cmp r0, #0x0
    ldreq r0, _LIT1
    moveq r2, #0x0
    streqh r2, [r0]
    ldr r0, _LIT0
    ldreq r1, _LIT2
    ldr r0, [r0]
    streqb r2, [r1]
    bl func_ov004_021f7cd8
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x51]
    bl func_ov004_021ede14
    bl func_ov004_021e3e48
    mov r0, #0x34
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3834
    mov r0, #0x2
    bl func_ov004_021e3ac0
    bl func_ov004_021edd68
    bl func_ov004_021edbe4
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021ff18c
    ldr r2, _LIT0
    ldr r1, _LIT3
    ldr r3, [r2]
    mov r2, #0x0
    str r0, [r3, #0xc]
    mov r0, #0x1
    mov r3, #0x6e
    bl func_ov004_02200b60
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x3c]
    bl func_ov004_021ed0f0
    bl func_ov004_021ecbe4
    ldr r0, _LIT4
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bb4
_LIT1: .word data_ov004_02293bb0
_LIT2: .word data_ov004_02293bac
_LIT3: .word func_ov004_021ecc38
_LIT4: .word func_ov004_021edb88
