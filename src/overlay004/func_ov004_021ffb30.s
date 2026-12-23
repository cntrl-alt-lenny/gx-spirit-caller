; func_ov004_021ffb30 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ffc50
        .global func_ov004_021ffb30
        .arm
func_ov004_021ffb30:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldrh r1, [r0]
    strh r1, [sp]
    ldrh r1, [r0, #0x2]
    strh r1, [sp, #0x2]
    ldrh r2, [r0]
    ldrh r1, [r0, #0x4]
    add r1, r2, r1
    strh r1, [sp, #0x4]
    ldrh r2, [r0, #0x2]
    ldrh r1, [r0, #0x6]
    add r0, sp, #0x0
    add r1, r2, r1
    strh r1, [sp, #0x6]
    bl func_ov004_021ffc50
    add sp, sp, #0xc
    ldmia sp!, {pc}
