; func_ov004_021f9044 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939dc
        .extern func_ov004_021f8e98
        .extern func_ov004_02200900
        .global func_ov004_021f9044
        .arm
func_ov004_021f9044:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x0
    ldr ip, [r1]
    mov lr, #0x1
    ldr r1, _LIT1
    mov r2, r0
    mov r3, #0x78
    strb lr, [ip, #0x18]
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x14]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939dc
_LIT1: .word func_ov004_021f8e98
