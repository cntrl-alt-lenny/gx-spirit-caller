; func_ov004_021f60a0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c0c
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e7958
        .extern func_ov004_021f5fe0
        .extern func_ov004_021f601c
        .global func_ov004_021f60a0
        .arm
func_ov004_021f60a0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f601c
    mov r0, #0x2d
    bl func_ov004_021e3a0c
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c0c
_LIT1: .word func_ov004_021f5fe0
