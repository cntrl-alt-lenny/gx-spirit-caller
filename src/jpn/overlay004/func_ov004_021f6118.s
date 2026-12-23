; func_ov004_021f6118 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939b0
        .extern func_ov004_021e7744
        .extern func_ov004_021f61d8
        .global func_ov004_021f6118
        .arm
func_ov004_021f6118:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r1, [r0]
    add r1, r1, #0x1
    strb r1, [r0]
    ldrb r0, [r0]
    cmp r0, #0x78
    addcc sp, sp, #0x4
    ldmccia sp!, {pc}
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939b0
_LIT1: .word func_ov004_021f61d8
