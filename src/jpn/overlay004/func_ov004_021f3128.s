; func_ov004_021f3128 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_02091680
        .extern func_ov004_021f2e4c
        .extern func_ov004_021f30a4
        .extern func_ov004_021f30dc
        .extern func_ov004_021f30e0
        .global func_ov004_021f3128
        .arm
func_ov004_021f3128:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0xa
    bl func_02091680
    bl func_ov004_021f2e4c
    bl func_ov004_021f30e0
    bl func_ov004_021f30dc
    bl func_ov004_021f30a4
    add sp, sp, #0x4
    ldmia sp!, {pc}
