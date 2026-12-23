; func_ov004_021ebda0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229393c
        .extern func_ov004_021e7744
        .extern func_ov004_021ec01c
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .global func_ov004_021ebda0
        .arm
func_ov004_021ebda0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f8924
    mov r0, #0x7
    bl func_ov004_021f8988
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT1
    strb r2, [r1]
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229393c
_LIT1: .word func_ov004_021ec01c
