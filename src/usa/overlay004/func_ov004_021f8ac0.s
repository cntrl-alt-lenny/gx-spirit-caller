; func_ov004_021f8ac0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220aed0
        .extern data_ov004_022939d8
        .extern func_ov004_021e3944
        .extern func_ov004_021f8a74
        .extern func_ov004_021fdb14
        .extern func_ov004_02200900
        .global func_ov004_021f8ac0
        .arm
func_ov004_021f8ac0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r0, [r1, r0, lsl #0x2]
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r2, _LIT1
    ldr r1, _LIT2
    str r0, [r2]
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200900
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0220aed0
_LIT1: .word data_ov004_022939d8
_LIT2: .word func_ov004_021f8a74
