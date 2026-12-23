; func_ov004_021f3520 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293980
        .extern func_ov004_021e37f8
        .extern func_ov004_021e3c34
        .extern func_ov004_021e7744
        .extern func_ov004_021f3448
        .extern func_ov004_021f3484
        .extern func_ov004_021f8988
        .global func_ov004_021f3520
        .arm
func_ov004_021f3520:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f3484
    bl func_ov004_021e3c34
    mov r0, #0x26
    bl func_ov004_021e37f8
    mov r0, #0x10
    bl func_ov004_021f8988
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293980
_LIT1: .word func_ov004_021f3448
