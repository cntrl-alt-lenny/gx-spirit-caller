; func_ov004_021f4b14 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021f48bc
        .extern func_ov004_021f49f8
        .extern func_ov004_021f49fc
        .global func_ov004_021f4b14
        .arm
func_ov004_021f4b14:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f49fc
    bl func_ov004_021f49f8
    bl func_ov004_021f48bc
    add sp, sp, #0x4
    ldmia sp!, {pc}
