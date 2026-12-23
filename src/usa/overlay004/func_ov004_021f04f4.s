; func_ov004_021f04f4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022093c0
        .extern data_ov004_02293964
        .extern data_ov004_0229396c
        .extern func_ov004_021f05fc
        .extern func_ov004_021f0930
        .global func_ov004_021f04f4
        .arm
func_ov004_021f04f4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r2, _LIT1
    strb r0, [r1]
    ldrb r0, [r2, r0]
    bl func_ov004_021f0930
    ldr r1, _LIT2
    strb r0, [r1]
    bl func_ov004_021f05fc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293964
_LIT1: .word data_ov004_022093c0
_LIT2: .word data_ov004_0229396c
