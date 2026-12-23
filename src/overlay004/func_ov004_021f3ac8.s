; func_ov004_021f3ac8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_02091768
        .extern func_ov004_021f3828
        .extern func_ov004_021f3a44
        .extern func_ov004_021f3a7c
        .extern func_ov004_021f3a80
        .global func_ov004_021f3ac8
        .arm
func_ov004_021f3ac8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0xa
    bl func_02091768
    bl func_ov004_021f3828
    bl func_ov004_021f3a80
    bl func_ov004_021f3a7c
    bl func_ov004_021f3a44
    add sp, sp, #0x4
    ldmia sp!, {pc}
