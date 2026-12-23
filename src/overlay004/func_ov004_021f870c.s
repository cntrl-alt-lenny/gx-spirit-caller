; func_ov004_021f870c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern OS_SPrintf
        .extern data_ov004_0220b0a4
        .extern data_ov004_02293c30
        .global func_ov004_021f870c
        .arm
func_ov004_021f870c:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldr r1, _LIT0
    ldr r2, _LIT1
    ldr r3, [r1]
    ldr r1, _LIT2
    add ip, r3, r2
    ldrb r2, [ip, #0x2]
    str r2, [sp]
    ldrb r2, [ip, #0x3]
    str r2, [sp, #0x4]
    ldrb r2, [r3, #0x4c8]
    ldrb r3, [ip, #0x1]
    bl OS_SPrintf
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c30
_LIT1: .word 0x000004c8
_LIT2: .word data_ov004_0220b0a4
