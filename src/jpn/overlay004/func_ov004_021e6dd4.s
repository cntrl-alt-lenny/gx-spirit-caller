; func_ov004_021e6dd4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022090f0
        .extern data_ov004_022938c0
        .extern func_ov004_021e62f4
        .extern func_ov004_021e6d50
        .extern func_ov004_0220086c
        .global func_ov004_021e6dd4
        .arm
func_ov004_021e6dd4:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    ldr r2, _LIT1
    ldr r3, [r1]
    ldr r1, _LIT2
    ldr ip, [r3, #0x34]
    ldrh r2, [r2, #0x26]
    ldr r3, [ip]
    mov r4, r0
    and r0, r3, r1
    mov r0, r0, lsr #0x10
    str r0, [sp]
    ldr r0, [ip]
    and r0, r0, #0xff
    sub r1, r0, #0xc
    str r0, [sp, #0x4]
    str r1, [sp, #0x4]
    cmp r1, r2
    ble .L_60
    mov r0, #0x3
    bl func_ov004_021e62f4
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_60:
    mov r1, r2
    mov r0, #0x3
    bl func_ov004_021e62f4
    mov r0, #0x4
    mov r1, #0xc0
    bl func_ov004_021e62f4
    ldr r1, _LIT3
    mov r0, r4
    bl func_ov004_0220086c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938c0
_LIT1: .word data_ov004_022090f0
_LIT2: .word 0x01ff0000
_LIT3: .word func_ov004_021e6d50
