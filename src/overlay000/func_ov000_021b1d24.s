; func_ov000_021b1d24 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov011_021d1d18
        .global func_ov000_021b1d24
        .arm
func_ov000_021b1d24:
    stmdb sp!, {r3, lr}
    bl func_ov011_021d1d18
    cmp r0, #0x0
    moveq r0, #0x1
    movne r0, #0x0
    ldmia sp!, {r3, pc}
