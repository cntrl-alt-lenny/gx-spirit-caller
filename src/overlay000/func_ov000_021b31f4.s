; func_ov000_021b31f4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Task_InvokeLocked
        .extern data_ov000_021c9d58
        .global func_ov000_021b31f4
        .arm
func_ov000_021b31f4:
    stmdb sp!, {r3, lr}
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    ldmeqia sp!, {r3, pc}
    bl Task_InvokeLocked
    ldr r0, _LIT0
    ldr r0, [r0, #0x4]
    bl Task_InvokeLocked
    ldr r0, _LIT0
    mov r1, #0x0
    str r1, [r0]
    str r1, [r0, #0x4]
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c9d58
