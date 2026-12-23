; func_ov004_021eaadc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021eaa78
        .extern func_ov004_021eaaac
        .extern func_ov004_021eaab0
        .global func_ov004_021eaadc
        .arm
func_ov004_021eaadc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eaab0
    bl func_ov004_021eaaac
    bl func_ov004_021eaa78
    add sp, sp, #0x4
    ldmia sp!, {pc}
