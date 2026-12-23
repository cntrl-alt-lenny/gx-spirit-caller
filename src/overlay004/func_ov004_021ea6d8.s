; func_ov004_021ea6d8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3030
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e407c
        .extern func_ov004_021e7958
        .extern func_ov004_021ea600
        .extern func_ov004_021ea63c
        .extern func_ov004_021f8be8
        .global func_ov004_021ea6d8
        .arm
func_ov004_021ea6d8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea63c
    mov r0, #0x1e
    bl func_ov004_021e3a0c
    mov r0, #0x0
    bl func_ov004_021e3030
    mov r0, #0x1
    bl func_ov004_021e407c
    mov r0, #0xb
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ea600
