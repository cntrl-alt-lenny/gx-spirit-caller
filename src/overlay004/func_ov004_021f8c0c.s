; func_ov004_021f8c0c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c34
        .extern func_ov004_021ff92c
        .extern func_ov004_02200aac
        .global func_ov004_021f8c0c
        .arm
func_ov004_021f8c0c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    ldr r1, [r1, #0x98]
    bl func_ov004_02200aac
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c34
