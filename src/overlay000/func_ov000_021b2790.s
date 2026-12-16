; func_ov000_021b2790 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021af47c
        .global func_ov000_021b2790
        .arm
func_ov000_021b2790:
    stmdb sp!, {r3, lr}
    bl func_ov000_021af47c
    cmp r0, #0x0
    moveq r0, #0x1
    movne r0, #0x0
    ldmia sp!, {r3, pc}
