; func_ov004_021fbe00 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02093bfc
        .extern func_ov004_021fcc30
        .global func_ov004_021fbe00
        .arm
func_ov004_021fbe00:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldrh r0, [r0, #0x2]
    cmp r0, #0x8
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021fcc30
    bl func_02093bfc
    add sp, sp, #0x4
    ldmia sp!, {pc}
