; func_ov000_021b1af8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b1af8
        .arm
func_ov000_021b1af8:
    mov r2, #0x0
    cmp r0, #0x0
    moveq r0, r2
    bxeq lr
    ldrsb r1, [r0], #0x1
    cmp r1, #0x0
    beq .L_2c
.L_1c:
    ldrsb r1, [r0], #0x1
    add r2, r2, #0x1
    cmp r1, #0x0
    bne .L_1c
.L_2c:
    mov r0, r2
    bx lr
