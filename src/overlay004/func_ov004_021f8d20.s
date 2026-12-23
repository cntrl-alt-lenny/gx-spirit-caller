; func_ov004_021f8d20 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220b130
        .extern data_ov004_02293c38
        .extern func_ov004_021e3b58
        .extern func_ov004_021f8cd4
        .extern func_ov004_021fdd74
        .extern func_ov004_02200b60
        .global func_ov004_021f8d20
        .arm
func_ov004_021f8d20:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r0, [r1, r0, lsl #0x2]
    bl func_ov004_021e3b58
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdd74
    ldr r2, _LIT1
    ldr r1, _LIT2
    str r0, [r2]
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200b60
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0220b130
_LIT1: .word data_ov004_02293c38
_LIT2: .word func_ov004_021f8cd4
