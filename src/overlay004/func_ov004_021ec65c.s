; func_ov004_021ec65c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ba8
        .extern func_ov004_021e7958
        .extern func_ov004_021ec71c
        .global func_ov004_021ec65c
        .arm
func_ov004_021ec65c:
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
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293ba8
_LIT1: .word func_ov004_021ec71c
