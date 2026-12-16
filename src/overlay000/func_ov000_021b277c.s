; func_ov000_021b277c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov012_021ca814
        .global func_ov000_021b277c
        .arm
func_ov000_021b277c:
    stmdb sp!, {r3, lr}
    mov r0, #0x0
    bl func_ov012_021ca814
    mov r0, #0x1
    ldmia sp!, {r3, pc}
