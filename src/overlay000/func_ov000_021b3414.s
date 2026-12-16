; func_ov000_021b3414 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b3414
        .arm
func_ov000_021b3414:
    ldr r2, [r0, #0x1c]
    and r1, r1, #0x1
    bic r2, r2, #0x1
    orr r1, r2, r1
    str r1, [r0, #0x1c]
    bx lr
