; func_ov000_021b20ec - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021aecd8
        .global func_ov000_021b20ec
        .arm
func_ov000_021b20ec:
    stmdb sp!, {r3, lr}
    bl func_ov000_021aecd8
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    ldmia sp!, {r3, pc}
