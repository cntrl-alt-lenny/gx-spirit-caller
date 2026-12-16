; func_ov000_021b24a8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021af378
        .global func_ov000_021b24a8
        .arm
func_ov000_021b24a8:
    stmdb sp!, {r3, lr}
    bl func_ov000_021af378
    cmp r0, #0x0
    moveq r0, #0x1
    movne r0, #0x0
    ldmia sp!, {r3, pc}
