; func_ov004_021f2e78 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02091768
        .extern func_ov004_021f2bd8
        .extern func_ov004_021f2df4
        .extern func_ov004_021f2e2c
        .extern func_ov004_021f2e30
        .global func_ov004_021f2e78
        .arm
func_ov004_021f2e78:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0xa
    bl func_02091768
    bl func_ov004_021f2bd8
    bl func_ov004_021f2e30
    bl func_ov004_021f2e2c
    bl func_ov004_021f2df4
    add sp, sp, #0x4
    ldmia sp!, {pc}
