; func_ov004_021eec60 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bbc
        .extern func_ov004_021e7958
        .extern func_ov004_021ef714
        .extern func_ov004_021fa81c
        .global func_ov004_021eec60
        .arm
func_ov004_021eec60:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa81c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r2, [r0]
    ldr r0, _LIT2
    ldr r3, [r2, #0x4]
    ldr r2, [r3]
    and r1, r2, r1
    str r1, [r3]
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bbc
_LIT1: .word 0xc1fffcff
_LIT2: .word func_ov004_021ef714
