; func_ov000_021b296c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_02036590
        .global func_ov000_021b296c
        .arm
func_ov000_021b296c:
    stmdb sp!, {r3, lr}
    mov r0, #0x8f00000
    mov r1, #0x0
    bl func_02036590
    mov r0, #0x1
    ldmia sp!, {r3, pc}
