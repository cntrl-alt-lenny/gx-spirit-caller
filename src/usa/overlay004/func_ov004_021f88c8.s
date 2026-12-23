; func_ov004_021f88c8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939d0
        .extern func_02044460
        .extern func_020a6764
        .extern func_ov004_021ff740
        .global func_ov004_021f88c8
        .arm
func_ov004_021f88c8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x20
    bl func_ov004_021ff740
    ldr r1, _LIT1
    ldr r2, _LIT2
    str r0, [r1]
    ldr r1, _LIT3
    add r0, r0, r2
    bl func_020a6764
    ldr r0, _LIT1
    ldr r0, [r0]
    bl func_02044460
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x000006f8
_LIT1: .word data_ov004_022939d0
_LIT2: .word 0x000004f8
_LIT3: .word 0x0000a001
