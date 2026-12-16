; func_ov000_021b1b88 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov011_021cef38
        .global func_ov000_021b1b88
        .arm
func_ov000_021b1b88:
    stmdb sp!, {r3, lr}
    mov r2, r0
    ldmia r2, {r0, r1, r2}
    bl func_ov011_021cef38
    mov r0, #0x1
    ldmia sp!, {r3, pc}
