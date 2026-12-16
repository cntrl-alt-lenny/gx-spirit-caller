; func_ov000_021b1dfc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_020139fc
        .global func_ov000_021b1dfc
        .arm
func_ov000_021b1dfc:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    bl func_020139fc
    mov r0, #0x1
    ldmia sp!, {r3, pc}
