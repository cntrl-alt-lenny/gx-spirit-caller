; func_ov004_02200260 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_020905dc
        .extern func_02090624
        .global func_ov004_02200260
        .arm
func_ov004_02200260:
    stmdb sp!, {r4, lr}
    mov r4, r0
    mov r0, #0x1
    bl func_020905dc
    ldr r3, [r4, #0x4]
    ldr r2, [r4]
    mov r1, #0x0
    str r3, [r2, #0x4]
    ldr r3, [r4]
    ldr r2, [r4, #0x4]
    str r3, [r2]
    str r1, [r4, #0x4]
    ldr r1, [r4, #0x4]
    str r1, [r4]
    bl func_02090624
    ldmia sp!, {r4, pc}
