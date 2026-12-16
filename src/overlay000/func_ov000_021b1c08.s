; func_ov000_021b1c08 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern GetSystemWork
        .global func_ov000_021b1c08
        .arm
func_ov000_021b1c08:
    stmdb sp!, {r3, lr}
    bl GetSystemWork
    ldr r1, [r0, #0x900]
    bic r1, r1, #0x600
    orr r1, r1, #0x600
    str r1, [r0, #0x900]
    mov r0, #0x1
    ldmia sp!, {r3, pc}
