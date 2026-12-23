; func_ov004_021f9f60 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939e4
        .extern func_ov004_021f9ed0
        .extern func_ov004_0220086c
        .global func_ov004_021f9f60
        .arm
func_ov004_021f9f60:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r3, [r1]
    ldrb r2, [r3, #0x1d]
    add r2, r2, #0x1
    strb r2, [r3, #0x1d]
    ldr r1, [r1]
    ldrb r1, [r1, #0x1d]
    cmp r1, #0x8
    addcc sp, sp, #0x4
    ldmccia sp!, {pc}
    ldr r1, _LIT1
    bl func_ov004_0220086c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939e4
_LIT1: .word func_ov004_021f9ed0
