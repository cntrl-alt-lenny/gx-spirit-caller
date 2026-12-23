; func_ov004_021e409c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938bc
        .extern func_ov004_021e4020
        .extern func_ov004_021e4964
        .extern func_ov004_0220086c
        .global func_ov004_021e409c
        .arm
func_ov004_021e409c:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    ldr r2, _LIT1
    ldr ip, [r1]
    mov r4, r0
    ldr r3, [ip, #0x60]
    mov r1, #0x1
    ldr r0, [r3]
    and r0, r0, r2
    mov r0, r0, lsr #0x10
    str r0, [sp]
    ldr r0, [r3]
    and r0, r0, #0xff
    str r0, [sp, #0x4]
    add r2, r0, #0xc
    str r2, [sp, #0x4]
    ldrb r0, [ip, #0x11d]
    bl func_ov004_021e4964
    ldr r0, [sp, #0x4]
    cmp r0, #0xc0
    addlt sp, sp, #0x8
    ldmltia sp!, {r4, pc}
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_0220086c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938bc
_LIT1: .word 0x01ff0000
_LIT2: .word func_ov004_021e4020
