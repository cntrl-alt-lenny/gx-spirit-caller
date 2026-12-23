; func_ov004_021edd14 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229394c
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_ov004_021e3620
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c34
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7744
        .extern func_ov004_021ec984
        .extern func_ov004_021ec9d8
        .extern func_ov004_021ece90
        .extern func_ov004_021ed928
        .extern func_ov004_021ed984
        .extern func_ov004_021edb08
        .extern func_ov004_021edbb4
        .extern func_ov004_021f7a78
        .extern func_ov004_021fef2c
        .extern func_ov004_021ff71c
        .extern func_ov004_02200900
        .global func_ov004_021edd14
        .arm
func_ov004_021edd14:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x5c
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r2, _LIT0
    mov r1, #0x0
    str r0, [r2]
    add r0, sp, #0x0
    bl func_ov004_021e76cc
    ldr r0, [sp]
    cmp r0, #0x0
    ldreq r0, _LIT1
    moveq r2, #0x0
    streqh r2, [r0]
    ldr r0, _LIT0
    ldreq r1, _LIT2
    ldr r0, [r0]
    streqb r2, [r1]
    bl func_ov004_021f7a78
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x51]
    bl func_ov004_021edbb4
    bl func_ov004_021e3c34
    mov r0, #0x34
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x2
    bl func_ov004_021e38ac
    bl func_ov004_021edb08
    bl func_ov004_021ed984
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021fef2c
    ldr r2, _LIT0
    ldr r1, _LIT3
    ldr r3, [r2]
    mov r2, #0x0
    str r0, [r3, #0xc]
    mov r0, #0x1
    mov r3, #0x6e
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x3c]
    bl func_ov004_021ece90
    bl func_ov004_021ec984
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293954
_LIT1: .word data_ov004_02293950
_LIT2: .word data_ov004_0229394c
_LIT3: .word func_ov004_021ec9d8
_LIT4: .word func_ov004_021ed928
