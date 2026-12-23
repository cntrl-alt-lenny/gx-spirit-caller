; func_ov004_021fcf58 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_020945f4
        .global func_ov004_021fcf58
        .arm
func_ov004_021fcf58:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x100
    add r0, r0, #0x100
    bl func_020945f4
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, #0x100
    bl func_020945f4
    ldr r0, _LIT0
    ldr r0, [r0]
    str r0, [r0, #0xab0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c6c
