; func_ov000_021b1e10 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_02013a38
        .global func_ov000_021b1e10
        .arm
func_ov000_021b1e10:
    stmdb sp!, {r3, lr}
    bl func_02013a38
    mov r0, #0x1
    ldmia sp!, {r3, pc}
