; func_ov000_021b3810 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Task_InvokeLocked
        .global func_ov000_021b3810
        .arm
func_ov000_021b3810:
    stmdb sp!, {r4, lr}
    movs r4, r0
    ldmeqia sp!, {r4, pc}
    ldr r0, [r4]
    cmp r0, #0x0
    beq .L_1c
    bl Task_InvokeLocked
.L_1c:
    mov r0, r4
    bl Task_InvokeLocked
    ldmia sp!, {r4, pc}
