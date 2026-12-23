; func_ov004_021f7de8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c2c
        .extern func_0209eb48
        .extern func_ov004_021f7c54
        .global func_ov004_021f7de8
        .arm
func_ov004_021f7de8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r2, [r0]
    ldr r0, _LIT2
    add r1, r2, r1
    bl func_0209eb48
    cmp r0, #0x2
    moveq r0, #0x1
    movne r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c2c
_LIT1: .word 0x00001648
_LIT2: .word func_ov004_021f7c54
