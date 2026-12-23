; func_ov004_021e3b8c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938b0
        .extern func_ov004_021e39a4
        .extern func_ov004_021ff6cc
        .global func_ov004_021e3b8c
        .arm
func_ov004_021e3b8c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e39a4
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938b0
