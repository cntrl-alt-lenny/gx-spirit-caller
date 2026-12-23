; func_ov004_021f89ac - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939d4
        .extern func_ov004_021ff6cc
        .extern func_ov004_0220084c
        .global func_ov004_021f89ac
        .arm
func_ov004_021f89ac:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    ldr r1, [r1, #0x98]
    bl func_ov004_0220084c
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939d4
