; func_ov004_021e4424 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b1c
        .extern func_ov004_021e43a8
        .extern func_ov004_021e4b78
        .extern func_ov004_021fe478
        .extern func_ov004_02200acc
        .global func_ov004_021e4424
        .arm
func_ov004_021e4424:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, #0x0
    ldr r0, [r0, #0xfc]
    bl func_ov004_021fe478
    ldr r3, [r0]
    ldr r1, _LIT1
    ldr r2, _LIT0
    and r1, r3, r1
    mov r1, r1, lsr #0x10
    str r1, [sp]
    ldr r1, [r0]
    ldr r0, [r2]
    and r1, r1, #0xff
    str r1, [sp, #0x4]
    add r2, r1, #0xc
    str r2, [sp, #0x4]
    ldrb r0, [r0, #0x11d]
    mov r1, #0x4
    bl func_ov004_021e4b78
    ldr r0, [sp, #0x4]
    cmp r0, #0xc0
    addlt sp, sp, #0x8
    ldmltia sp!, {r4, pc}
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_02200acc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b1c
_LIT1: .word 0x01ff0000
_LIT2: .word func_ov004_021e43a8
