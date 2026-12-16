; func_ov000_021b27f8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_ov000_021af47c
        .extern func_ov000_021af5e0
        .global func_ov000_021b27f8
        .arm
func_ov000_021b27f8:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov000_021af47c
    cmp r0, #0x0
    movne r0, #0x0
    ldmneia sp!, {r4, pc}
    ldmia r4, {r0, r1}
    bl func_ov000_021af5e0
    mov r0, #0x1
    ldmia sp!, {r4, pc}
