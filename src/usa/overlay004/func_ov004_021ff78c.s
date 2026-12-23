; func_ov004_021ff78c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a28
        .extern func_0207d3e8
        .global func_ov004_021ff78c
        .arm
func_ov004_021ff78c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_0207d3e8
    ldr r0, _LIT0
    mov r1, #0x0
    str r1, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a28
