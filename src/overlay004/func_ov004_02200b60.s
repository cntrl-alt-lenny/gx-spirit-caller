; func_ov004_02200b60 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_02200ad4
        .global func_ov004_02200b60
        .arm
func_ov004_02200b60:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov ip, #0x0
    str ip, [sp]
    bl func_ov004_02200ad4
    add sp, sp, #0x4
    ldmia sp!, {pc}
