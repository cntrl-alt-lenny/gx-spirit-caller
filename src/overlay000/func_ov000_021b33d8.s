; func_ov000_021b33d8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b33d8
        .arm
func_ov000_021b33d8:
    str r1, [r0, #0xc]
    ldr r3, [r0, #0x1c]
    mov r1, r2, lsl #0x1c
    bic r2, r3, #0x3c
    orr r1, r2, r1, lsr #0x1a
    orr r1, r1, #0x2
    str r1, [r0, #0x1c]
    bx lr
