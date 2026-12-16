; func_ov000_021b1e2c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_020139e4
        .global func_ov000_021b1e2c
        .arm
func_ov000_021b1e2c:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    bl func_020139e4
    mov r0, #0x1
    ldmia sp!, {r3, pc}
