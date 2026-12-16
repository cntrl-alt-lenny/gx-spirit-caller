; func_ov000_021b5358 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Task_InvokeLocked
        .global func_ov000_021b5358
        .arm
func_ov000_021b5358:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, [r4]
    cmp r0, #0x0
    beq .L_20
    bl Task_InvokeLocked
    mov r0, #0x0
    str r0, [r4]
.L_20:
    ldr r0, [r4, #0xc]
    cmp r0, #0x0
    beq .L_38
    bl Task_InvokeLocked
    mov r0, #0x0
    str r0, [r4, #0xc]
.L_38:
    ldr r0, [r4, #0x2c]
    bic r0, r0, #0x1
    str r0, [r4, #0x2c]
    ldmia sp!, {r4, pc}
