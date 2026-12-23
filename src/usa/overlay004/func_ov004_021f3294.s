; func_ov004_021f3294 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229397c
        .extern func_ov004_021e2e1c
        .extern func_ov004_021e37f8
        .extern func_ov004_021e3c34
        .extern func_ov004_021e7744
        .extern func_ov004_021f31bc
        .extern func_ov004_021f31f8
        .global func_ov004_021f3294
        .arm
func_ov004_021f3294:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f31f8
    bl func_ov004_021e3c34
    mov r0, #0x2a
    bl func_ov004_021e37f8
    mov r0, #0x2
    bl func_ov004_021e2e1c
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229397c
_LIT1: .word func_ov004_021f31bc
