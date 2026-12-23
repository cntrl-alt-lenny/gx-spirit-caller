; func_ov004_021fb844 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021fc0f0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fb844
        .arm
func_ov004_021fb844:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fc0f0
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0xa
    bl func_ov004_021fc9d0
    add sp, sp, #0x4
    ldmia sp!, {pc}
