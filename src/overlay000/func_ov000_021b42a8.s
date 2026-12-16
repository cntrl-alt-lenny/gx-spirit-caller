; func_ov000_021b42a8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b42a8
        .arm
func_ov000_021b42a8:
    stmdb sp!, {r3, lr}
    ldr r3, [r0, #0x8]
    cmp r3, #0x0
    moveq r2, #0x0
    beq .L_44
    ldr ip, [r0]
    sub lr, r3, #0x1
    mov r3, #0x1c
    mla ip, lr, r3, ip
    str r2, [ip, #0x18]
    ldr r2, [r0, #0x8]
    ldr lr, [r0]
    sub ip, r2, #0x1
    mla r2, ip, r3, lr
    ldr r3, [r0, #0x4]
    ldr r2, [r2, #0x18]
    add r2, r3, r2
.L_44:
    str r2, [r0, #0x4]
    ldr r3, [r0, #0x8]
    mov r2, #0x1c
    mul r2, r3, r2
    add r3, r3, #0x1
    str r3, [r0, #0x8]
    ldr r3, [r0]
    ldr r0, [r1]
    add ip, r3, r2
    str r0, [r3, r2]
    ldr r0, [r1, #0x4]
    str r0, [ip, #0x4]
    ldr r0, [r1, #0x8]
    str r0, [ip, #0x8]
    ldmia sp!, {r3, pc}
