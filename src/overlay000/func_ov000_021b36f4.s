; func_ov000_021b36f4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Fill32
        .extern Task_PostLocked
        .extern func_ov000_021b3920
        .global func_ov000_021b36f4
        .arm
func_ov000_021b36f4:
    stmdb sp!, {r4, r5, r6, lr}
    mov r6, r0
    ldr r4, [r6]
    mov r5, r1
    cmp r4, #0x0
    bne .L_3c
    mov r0, #0x14
    mov r1, #0x4
    mov r2, #0x0
    bl Task_PostLocked
    mov r4, r0
    mov r1, r4
    mov r0, #0x0
    mov r2, #0x14
    bl Fill32
.L_3c:
    mov r0, r4
    mov r1, r5
    bl func_ov000_021b3920
    str r4, [r6]
    ldmia sp!, {r4, r5, r6, pc}
