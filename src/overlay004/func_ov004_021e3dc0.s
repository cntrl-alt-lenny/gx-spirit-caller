; func_ov004_021e3dc0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b10
        .extern func_ov004_021ff97c
        .global func_ov004_021e3dc0
        .arm
func_ov004_021e3dc0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x10
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r1, _LIT0
    str r0, [r1]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b10
