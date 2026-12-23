; func_ov004_021fb174 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_020a39ec
        .extern func_ov004_021fae20
        .global func_ov004_021fb174
        .arm
func_ov004_021fb174:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x6
    bl func_ov004_021fae20
    bl func_020a39ec
    add sp, sp, #0x4
    ldmia sp!, {pc}
