; func_ov004_021f84f8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern OS_SPrintf
        .extern data_ov004_0220ae44
        .extern data_ov004_022939d0
        .global func_ov004_021f84f8
        .arm
func_ov004_021f84f8:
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
    ldrb r2, [r3, #0x4c4]
    ldrb r3, [ip, #0x1]
    bl OS_SPrintf
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939d0
_LIT1: .word 0x000004c4
_LIT2: .word data_ov004_0220ae44
