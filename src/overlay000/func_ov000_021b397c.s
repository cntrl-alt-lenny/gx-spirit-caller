; func_ov000_021b397c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_0208c1a0
        .extern func_0208c428
        .extern func_ov000_021b3c78
        .extern func_ov000_021b3d9c
        .global func_ov000_021b397c
        .arm
func_ov000_021b397c:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    sub sp, sp, #0x30
    mov r8, r0
    ldr r0, [r8, #0x8]
    mov r6, #0x1
    sub r0, r0, #0x1
    cmp r0, #0x1
    ble .L_c0
    mov r7, #0x1c
    add r5, sp, #0x24
    add r4, sp, #0x18
    mov r9, r7
    mov sl, r7
.L_34:
    ldr r3, [r8]
    add r1, r6, #0x1
    mla r0, r1, r9, r3
    mov r2, r5
    add r1, r3, r7
    bl func_0208c428
    ldr r3, [r8]
    sub r1, r6, #0x1
    mla r0, r1, sl, r3
    mov r2, r4
    add r1, r3, r7
    bl func_0208c428
    mov r0, r5
    mov r1, r5
    bl func_0208c1a0
    mov r0, r4
    mov r1, r4
    bl func_0208c1a0
    mov r0, r5
    mov r1, r4
    ldr r2, [r8]
    add r2, r2, r7
    add r2, r2, #0xc
    bl func_0208c428
    ldr r0, [r8]
    add r1, r0, r7
    add r0, r1, #0xc
    add r1, r1, #0xc
    bl func_0208c1a0
    add r7, r7, #0x1c
    add r6, r6, #0x1
    ldr r0, [r8, #0x8]
    sub r0, r0, #0x1
    cmp r6, r0
    blt .L_34
.L_c0:
    add r0, sp, #0xc
    mov r1, r8
    mov r2, #0x0
    bl func_ov000_021b3c78
    ldr r3, [r8]
    ldr r1, [sp, #0xc]
    add r0, sp, #0x0
    str r1, [r3, #0xc]
    ldr r2, [sp, #0x10]
    mov r1, r8
    str r2, [r3, #0x10]
    ldr r2, [sp, #0x14]
    str r2, [r3, #0x14]
    ldr r2, [r8, #0x8]
    sub r2, r2, #0x1
    bl func_ov000_021b3d9c
    ldr r0, [r8, #0x8]
    ldr r2, [r8]
    sub r1, r0, #0x1
    mov r0, #0x1c
    mla r2, r1, r0, r2
    ldr r0, [sp]
    str r0, [r2, #0xc]
    ldr r0, [sp, #0x4]
    str r0, [r2, #0x10]
    ldr r0, [sp, #0x8]
    str r0, [r2, #0x14]
    ldr r0, [r8, #0x10]
    bic r0, r0, #0x1
    orr r0, r0, #0x1
    str r0, [r8, #0x10]
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
