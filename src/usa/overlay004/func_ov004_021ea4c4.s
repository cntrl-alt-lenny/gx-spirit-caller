; func_ov004_021ea4c4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e2e1c
        .extern func_ov004_021e37f8
        .extern func_ov004_021e3e68
        .extern func_ov004_021e7744
        .extern func_ov004_021ea3ec
        .extern func_ov004_021ea428
        .extern func_ov004_021f8988
        .global func_ov004_021ea4c4
        .arm
func_ov004_021ea4c4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ea428
    mov r0, #0x1e
    bl func_ov004_021e37f8
    mov r0, #0x0
    bl func_ov004_021e2e1c
    mov r0, #0x1
    bl func_ov004_021e3e68
    mov r0, #0xb
    bl func_ov004_021f8988
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ea3ec
