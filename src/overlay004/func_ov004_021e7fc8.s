; func_ov004_021e7fc8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b50
        .extern func_ov004_021fe9f0
        .extern func_ov004_021ff9a0
        .global func_ov004_021e7fc8
        .arm
func_ov004_021e7fc8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x64
    mov r1, #0x4
    bl func_ov004_021ff9a0
    mov r1, r0
    ldr r3, _LIT0
    mov r0, #0x8
    mov r2, #0xc
    str r1, [r3]
    bl func_ov004_021fe9f0
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x60]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b50
