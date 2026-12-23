; func_ov004_021e5f48 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938c0
        .extern func_ov004_021e5ed0
        .extern func_ov004_021e62f4
        .extern func_ov004_0220086c
        .global func_ov004_021e5f48
        .arm
func_ov004_021e5f48:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    ldr r1, _LIT1
    ldr r3, [r0, #0x28]
    mov r0, #0x2
    ldr r2, [r3]
    and r1, r2, r1
    mov r1, r1, lsr #0x10
    str r1, [sp]
    ldr r1, [r3]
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
_LIT2: .word func_ov004_021e5ed0
