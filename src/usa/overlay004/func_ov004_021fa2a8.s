; func_ov004_021fa2a8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939e4
        .extern func_ov004_021f9f60
        .extern func_ov004_0220084c
        .extern func_ov004_02200900
        .global func_ov004_021fa2a8
        .arm
func_ov004_021fa2a8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, _LIT0
    mvn ip, #0x0
    ldr r3, [r2]
    mov r1, r0
    strb ip, [r3, #0x1b]
    ldr r3, [r2]
    ldrh r0, [r3, #0x18]
    add r0, r0, #0x1
    strh r0, [r3, #0x18]
    ldr r0, [r2]
    ldrh r0, [r0, #0x18]
    cmp r0, #0x78
    addcc sp, sp, #0x4
    ldmccia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_0220084c
    ldr r1, _LIT1
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x14]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939e4
_LIT1: .word func_ov004_021f9f60
