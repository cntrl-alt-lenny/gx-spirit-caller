; func_ov004_021faf14 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_020a38f8
        .extern func_ov004_021fabc0
        .global func_ov004_021faf14
        .arm
func_ov004_021faf14:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x6
    bl func_ov004_021fabc0
    bl func_020a38f8
    add sp, sp, #0x4
    ldmia sp!, {pc}
