; func_ov000_021b0f3c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_0201ab44
        .global func_ov000_021b0f3c
        .arm
func_ov000_021b0f3c:
    stmdb sp!, {r4, lr}
    ldr r2, [r1]
    mov r4, r0
    cmp r2, #0xf
    beq .L_20
    cmp r2, #0x32
    beq .L_30
    ldmia sp!, {r4, pc}
.L_20:
    bl func_0201ab44
    add r0, r0, #0x1
    str r0, [r4]
    ldmia sp!, {r4, pc}
.L_30:
    ldr r0, [r4]
    cmp r0, #0x2
    beq .L_4c
    cmp r0, #0x3
    moveq r0, #0x41
    streq r0, [r1]
    ldmia sp!, {r4, pc}
.L_4c:
    mov r0, #0x39
    str r0, [r1]
    ldmia sp!, {r4, pc}
