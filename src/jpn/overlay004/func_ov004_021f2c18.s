; func_ov004_021f2c18 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_02091680
        .extern func_ov004_021f2978
        .extern func_ov004_021f2b94
        .extern func_ov004_021f2bcc
        .extern func_ov004_021f2bd0
        .global func_ov004_021f2c18
        .arm
func_ov004_021f2c18:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0xa
    bl func_02091680
    bl func_ov004_021f2978
    bl func_ov004_021f2bd0
    bl func_ov004_021f2bcc
    bl func_ov004_021f2b94
    add sp, sp, #0x4
    ldmia sp!, {pc}
