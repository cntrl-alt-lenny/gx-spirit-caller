; func_ov004_021e6038 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938c0
        .extern func_ov004_021e5fc0
        .extern func_ov004_021e62f4
        .extern func_ov004_021fe218
        .extern func_ov004_0220086c
        .global func_ov004_021e6038
        .arm
func_ov004_021e6038:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x0
    ldr r0, [r0, #0x40]
    bl func_ov004_021fe218
    ldr r2, [r0]
    ldr r1, _LIT1
    and r1, r2, r1
    mov r1, r1, lsr #0x10
    str r1, [sp]
    ldr r1, [r0]
    mov r0, #0x4
    and r1, r1, #0xff
    str r1, [sp, #0x4]
    add r1, r1, #0xc
    str r1, [sp, #0x4]
    bl func_ov004_021e62f4
    ldr r0, [sp, #0x4]
    cmp r0, #0xc0
    addlt sp, sp, #0x8
    ldmltia sp!, {r4, pc}
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_0220086c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938c0
_LIT1: .word 0x01ff0000
_LIT2: .word func_ov004_021e5fc0
