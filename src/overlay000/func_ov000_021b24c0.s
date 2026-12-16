; func_ov000_021b24c0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021aed38
        .global func_ov000_021b24c0
        .arm
func_ov000_021b24c0:
    stmdb sp!, {r3, lr}
    mov r1, r0
    ldmia r1, {r0, r1}
    bl func_ov000_021aed38
    mov r0, #0x1
    ldmia sp!, {r3, pc}
