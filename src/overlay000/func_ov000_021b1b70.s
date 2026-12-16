; func_ov000_021b1b70 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern GetSystemWork
        .global func_ov000_021b1b70
        .arm
func_ov000_021b1b70:
    stmdb sp!, {r3, lr}
    bl GetSystemWork
    ldr r0, [r0, #0x8e8]
    mov r0, r0, lsl #0x18
    mov r0, r0, lsr #0x18
    ldmia sp!, {r3, pc}
