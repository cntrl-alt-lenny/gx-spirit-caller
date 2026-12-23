; func_ov004_021f23c0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021f1b80
        .extern func_ov004_021f20e8
        .global func_ov004_021f23c0
        .arm
func_ov004_021f23c0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f20e8
    bl func_ov004_021f1b80
    add sp, sp, #0x4
    ldmia sp!, {pc}
