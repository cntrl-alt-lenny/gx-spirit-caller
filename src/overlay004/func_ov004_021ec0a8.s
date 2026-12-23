; func_ov004_021ec0a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ec274
        .extern func_ov004_021ec2d4
        .extern func_ov004_02200044
        .extern func_ov004_02200b7c
        .global func_ov004_021ec0a8
        .arm
func_ov004_021ec0a8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_02200044
    mov r0, #0x0
    bl func_ov004_02200b7c
    bl func_ov004_021ec2d4
    bl func_ov004_021ec274
    add sp, sp, #0x4
    ldmia sp!, {pc}
