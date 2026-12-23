; func_ov004_02200900 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_02200874
        .global func_ov004_02200900
        .arm
func_ov004_02200900:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov ip, #0x0
    str ip, [sp]
    bl func_ov004_02200874
    add sp, sp, #0x4
    ldmia sp!, {pc}
