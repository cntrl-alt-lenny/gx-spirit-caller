; func_ov000_021b1cfc - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_02018b34
        .global func_ov000_021b1cfc
        .arm
func_ov000_021b1cfc:
    stmdb sp!, {r3, lr}
    ldr r0, [r0]
    bl func_02018b34
    mov r0, #0x1
    ldmia sp!, {r3, pc}
