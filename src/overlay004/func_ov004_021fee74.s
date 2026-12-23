; func_ov004_021fee74 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_021fee74
        .arm
func_ov004_021fee74:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r2, [r0, #0x18]
    blx r2
    add sp, sp, #0x4
    ldmia sp!, {pc}
