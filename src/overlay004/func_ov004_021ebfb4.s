; func_ov004_021ebfb4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b9c
        .extern func_ov004_021e7958
        .extern func_ov004_021ec230
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .global func_ov004_021ebfb4
        .arm
func_ov004_021ebfb4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f8b84
    mov r0, #0x7
    bl func_ov004_021f8be8
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT1
    strb r2, [r1]
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b9c
_LIT1: .word func_ov004_021ec230
