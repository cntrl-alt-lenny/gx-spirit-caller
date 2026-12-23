; func_ov004_021fa84c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c44
        .extern func_ov004_021fa1c0
        .extern func_ov004_02200aac
        .extern func_ov004_02200b60
        .global func_ov004_021fa84c
        .arm
func_ov004_021fa84c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    ldr r1, [r1, #0x14]
    bl func_ov004_02200aac
    ldr r1, _LIT1
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x14]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c44
_LIT1: .word func_ov004_021fa1c0
