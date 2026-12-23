; func_ov004_021ebe94 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021ec060
        .extern func_ov004_021ec094
        .extern func_ov004_021ffde4
        .extern func_ov004_0220091c
        .global func_ov004_021ebe94
        .arm
func_ov004_021ebe94:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ffde4
    mov r0, #0x0
    bl func_ov004_0220091c
    bl func_ov004_021ec094
    bl func_ov004_021ec060
    add sp, sp, #0x4
    ldmia sp!, {pc}
