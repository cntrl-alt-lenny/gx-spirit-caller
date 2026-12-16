; func_ov000_021b11d0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021b0f94
        .global func_ov000_021b11d0
        .arm
func_ov000_021b11d0:
    stmdb sp!, {r3, lr}
    sub sp, sp, #0x8
    ldr lr, [sp, #0x10]
    mov ip, #0x1
    str lr, [sp]
    str ip, [sp, #0x4]
    bl func_ov000_021b0f94
    add sp, sp, #0x8
    ldmia sp!, {r3, pc}
