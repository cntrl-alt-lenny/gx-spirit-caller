; func_ov000_021b3458 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b3458
        .arm
func_ov000_021b3458:
    ldr r1, [r0, #0x18]
    ldr r0, [r0, #0x10]
    cmp r1, #0x1
    moveq r1, #0x6400000
    movne r1, #0x6600000
    add r0, r0, r1
    bx lr
