; func_ov004_021ff9ec - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c88
        .extern func_0207d4d0
        .global func_ov004_021ff9ec
        .arm
func_ov004_021ff9ec:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_0207d4d0
    ldr r0, _LIT0
    mov r1, #0x0
    str r1, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c88
