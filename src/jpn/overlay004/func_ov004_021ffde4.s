; func_ov004_021ffde4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021ffb34
        .extern func_ov004_021ffcdc
        .global func_ov004_021ffde4
        .arm
func_ov004_021ffde4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ffcdc
    bl func_ov004_021ffb34
    add sp, sp, #0x4
    ldmia sp!, {pc}
