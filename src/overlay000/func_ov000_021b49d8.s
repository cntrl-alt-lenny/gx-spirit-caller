; func_ov000_021b49d8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b49d8
        .arm
func_ov000_021b49d8:
    ldr r0, [r0, #0x4]
    cmp r0, #0x0
    moveq r0, #0x1
    movne r0, #0x0
    bx lr
