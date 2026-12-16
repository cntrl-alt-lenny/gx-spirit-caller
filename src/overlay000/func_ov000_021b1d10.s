; func_ov000_021b1d10 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov011_021d1b70
        .global func_ov000_021b1d10
        .arm
func_ov000_021b1d10:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    bl func_ov011_021d1b70
    mov r0, #0x1
    ldmia sp!, {r3, pc}
