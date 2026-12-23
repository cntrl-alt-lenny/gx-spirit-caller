; func_ov004_021ea76c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e37f8
        .extern func_ov004_021e7744
        .extern func_ov004_021ea6b4
        .extern func_ov004_021ea6f0
        .global func_ov004_021ea76c
        .arm
func_ov004_021ea76c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea6f0
    mov r0, #0x1f
    bl func_ov004_021e37f8
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ea6b4
