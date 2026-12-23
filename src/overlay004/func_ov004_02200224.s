; func_ov004_02200224 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_020905dc
        .extern func_02090624
        .global func_ov004_02200224
        .arm
func_ov004_02200224:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r5, r0
    mov r0, #0x1
    mov r4, r1
    bl func_020905dc
    ldr r1, [r5]
    str r4, [r1, #0x4]
    ldr r1, [r5]
    str r1, [r4]
    str r5, [r4, #0x4]
    str r4, [r5]
    bl func_02090624
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
