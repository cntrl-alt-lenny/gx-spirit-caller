; func_ov000_021b3920 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Task_InvokeLocked
        .extern Task_PostLocked
        .global func_ov000_021b3920
        .arm
func_ov000_021b3920:
    stmdb sp!, {r3, r4, r5, lr}
    mov r5, r0
    mov r0, #0x0
    str r0, [r5, #0x8]
    ldr r0, [r5]
    mov r4, r1
    cmp r0, #0x0
    beq .L_30
    ldr r1, [r5, #0xc]
    cmp r4, r1
    ble .L_30
    bl Task_InvokeLocked
.L_30:
    mov r0, #0x1c
    mul r0, r4, r0
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    str r0, [r5]
    str r4, [r5, #0xc]
    ldr r0, [r5, #0x10]
    bic r0, r0, #0x1
    str r0, [r5, #0x10]
    ldmia sp!, {r3, r4, r5, pc}
