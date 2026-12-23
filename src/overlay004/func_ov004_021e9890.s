; func_ov004_021e9890 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e982c
        .extern func_ov004_021e9860
        .extern func_ov004_021e9864
        .global func_ov004_021e9890
        .arm
func_ov004_021e9890:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9864
    bl func_ov004_021e9860
    bl func_ov004_021e982c
    add sp, sp, #0x4
    ldmia sp!, {pc}
