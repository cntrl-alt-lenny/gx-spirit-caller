; func_ov004_021eaa1c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e37f8
        .extern func_ov004_021e7744
        .extern func_ov004_021ea964
        .extern func_ov004_021ea9a0
        .global func_ov004_021eaa1c
        .arm
func_ov004_021eaa1c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea9a0
    mov r0, #0x1a
    bl func_ov004_021e37f8
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ea964
