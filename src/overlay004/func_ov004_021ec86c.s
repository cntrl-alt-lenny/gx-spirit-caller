; func_ov004_021ec86c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ba8
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e3e48
        .extern func_ov004_021e7958
        .extern func_ov004_021ec7ac
        .extern func_ov004_021ec7e8
        .extern func_ov004_021f8be8
        .global func_ov004_021ec86c
        .arm
func_ov004_021ec86c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021ec7e8
    bl func_ov004_021e3e48
    mov r0, #0x23
    bl func_ov004_021e3a0c
    mov r0, #0x10
    bl func_ov004_021f8be8
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293ba8
_LIT1: .word func_ov004_021ec7ac
