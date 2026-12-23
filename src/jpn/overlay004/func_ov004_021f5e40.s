; func_ov004_021f5e40 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939ac
        .extern func_ov004_021e37f8
        .extern func_ov004_021e7744
        .extern func_ov004_021f5d80
        .extern func_ov004_021f5dbc
        .global func_ov004_021f5e40
        .arm
func_ov004_021f5e40:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f5dbc
    mov r0, #0x2d
    bl func_ov004_021e37f8
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939ac
_LIT1: .word func_ov004_021f5d80
