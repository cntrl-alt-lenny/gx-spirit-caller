; func_ov004_021f3868 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_02091680
        .extern func_ov004_021f35c8
        .extern func_ov004_021f37e4
        .extern func_ov004_021f381c
        .extern func_ov004_021f3820
        .global func_ov004_021f3868
        .arm
func_ov004_021f3868:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0xa
    bl func_02091680
    bl func_ov004_021f35c8
    bl func_ov004_021f3820
    bl func_ov004_021f381c
    bl func_ov004_021f37e4
    add sp, sp, #0x4
    ldmia sp!, {pc}
