; func_ov000_021b26d8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_020139b4
        .extern func_ov000_021af560
        .extern func_ov000_021b2624
        .global func_ov000_021b26d8
        .arm
func_ov000_021b26d8:
    stmdb sp!, {r3, r4, r5, lr}
    mov r5, r0
    ldr r2, [r5, #0x4]
    mvn r1, #0x0
    cmp r2, r1
    ldr r2, [r5, #0x8]
    ldr r4, [r5]
    bne .L_28
    bl func_ov000_021b2624
    b .L_54
.L_28:
    cmp r2, r1
    bne .L_38
    bl func_020139b4
    mov r2, r0
.L_38:
    ldr r1, [r5]
    mvn r0, #0x0
    cmp r1, r0
    moveq r4, #0x1
    ldr r1, [r5, #0x4]
    mov r0, r4
    bl func_ov000_021af560
.L_54:
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, pc}
