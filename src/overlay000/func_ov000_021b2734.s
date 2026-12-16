; func_ov000_021b2734 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern func_020139b4
        .extern func_02018b14
        .extern func_ov000_021af4d8
        .extern func_ov011_021caafc
        .global func_ov000_021b2734
        .arm
func_ov000_021b2734:
    stmdb sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x8
    add r0, sp, #0x4
    add r1, sp, #0x0
    bl func_ov011_021caafc
    mov r5, r0
    ldr r0, [sp, #0x4]
    ldr r1, [sp]
    bl func_02018b14
    mov r4, r0
    bl func_020139b4
    mov r2, r0
    mov r0, r4
    mov r1, r5
    bl func_ov000_021af4d8
    mov r0, #0x1
    add sp, sp, #0x8
    ldmia sp!, {r3, r4, r5, pc}
