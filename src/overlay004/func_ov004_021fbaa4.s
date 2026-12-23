; func_ov004_021fbaa4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021fc350
        .extern func_ov004_021fcc30
        .global func_ov004_021fbaa4
        .arm
func_ov004_021fbaa4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fc350
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0xa
    bl func_ov004_021fcc30
    add sp, sp, #0x4
    ldmia sp!, {pc}
