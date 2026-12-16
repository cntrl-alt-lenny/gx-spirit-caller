; func_ov000_021b44b4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b44b4
        .arm
func_ov000_021b44b4:
    ldr r0, [r1, #0x4]
    cmp r0, #0x0
    moveq r0, #0x0
    beq .L_20
    sub r2, r0, #0x1
    str r2, [r1, #0x4]
    ldr r0, [r1]
    add r0, r0, r2, lsl #0x2
.L_20:
    ldr r0, [r0]
    bx lr
