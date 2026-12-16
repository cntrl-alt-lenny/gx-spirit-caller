; func_ov000_021b342c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b342c
        .arm
func_ov000_021b342c:
    ldr r3, [r0, #0x1c]
    mov r3, r3, lsl #0x14
    mov r3, r3, lsr #0x1a
    add r3, r3, #0x3
    bic r3, r3, #0x3
    str r3, [r1]
    ldr r0, [r0, #0x1c]
    mov r0, r0, lsl #0xe
    mov r0, r0, lsr #0x1a
    str r0, [r2]
    bx lr
