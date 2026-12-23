; func_ov004_021eff0c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e7744
        .extern func_ov004_021efa5c
        .extern func_ov004_021efa98
        .extern func_ov004_021efe70
        .global func_ov004_021eff0c
        .arm
func_ov004_021eff0c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021efe70
    bl func_ov004_021efa98
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021efa5c
