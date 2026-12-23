; func_ov004_021ebf40 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b98
        .extern func_ov004_021e3030
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e7958
        .extern func_ov004_021e8370
        .extern func_ov004_021ebb10
        .extern func_ov004_021ebe68
        .extern func_ov004_021ebea4
        .extern func_ov004_021f8be8
        .global func_ov004_021ebf40
        .arm
func_ov004_021ebf40:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    bl func_ov004_021e8370
    ldr r0, _LIT1
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021ebea4
    mov r0, #0x1c
    bl func_ov004_021e3a0c
    mov r0, #0x0
    bl func_ov004_021e3030
    mov r0, #0xb
    bl func_ov004_021f8be8
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ebb10
_LIT1: .word data_ov004_02293b98
_LIT2: .word func_ov004_021ebe68
