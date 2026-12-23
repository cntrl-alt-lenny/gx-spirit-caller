; func_ov004_021f6340 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939b0
        .extern func_ov004_021e37f8
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021f6268
        .extern func_ov004_021f62a4
        .extern func_ov004_021f8988
        .global func_ov004_021f6340
        .arm
func_ov004_021f6340:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f62a4
    mov r0, #0x8
    bl func_ov004_021e3c54
    mov r0, #0x29
    bl func_ov004_021e37f8
    mov r0, #0x10
    bl func_ov004_021f8988
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939b0
_LIT1: .word func_ov004_021f6268
