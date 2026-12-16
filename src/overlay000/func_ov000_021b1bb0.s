; func_ov000_021b1bb0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern GetSystemWork
        .global func_ov000_021b1bb0
        .arm
func_ov000_021b1bb0:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl GetSystemWork
    ldr r2, [r0, #0x900]
    ldr r1, [r4]
    bic r2, r2, #0x800
    mov r1, r1, lsl #0x1f
    orr r1, r2, r1, lsr #0x14
    str r1, [r0, #0x900]
    mov r0, #0x1
    ldmia sp!, {r4, pc}
