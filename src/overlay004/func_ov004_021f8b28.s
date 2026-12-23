; func_ov004_021f8b28 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .extern func_020444b0
        .extern func_020a6858
        .extern func_ov004_021ff9a0
        .global func_ov004_021f8b28
        .arm
func_ov004_021f8b28:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x20
    bl func_ov004_021ff9a0
    ldr r1, _LIT1
    ldr r2, _LIT2
    str r0, [r1]
    ldr r1, _LIT3
    add r0, r0, r2
    bl func_020a6858
    ldr r0, _LIT1
    ldr r0, [r0]
    bl func_020444b0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x000006f8
_LIT1: .word data_ov004_02293c30
_LIT2: .word 0x000004f8
_LIT3: .word 0x0000a001
