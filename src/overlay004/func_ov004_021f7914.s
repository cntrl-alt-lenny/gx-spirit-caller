; func_ov004_021f7914 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c28
        .extern func_ov004_021fe484
        .extern func_ov004_021ff92c
        .extern func_ov004_02200aa0
        .global func_ov004_021f7914
        .arm
func_ov004_021f7914:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    ldr r1, [r1, #0xc]
    bl func_ov004_02200aa0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0]
    bl func_ov004_021fe484
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c28
