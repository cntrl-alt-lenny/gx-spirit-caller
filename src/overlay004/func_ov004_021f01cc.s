; func_ov004_021f01cc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bd4
        .extern func_ov004_021e7958
        .extern func_ov004_021f01a0
        .extern func_ov004_021f711c
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa838
        .extern func_ov004_021fa84c
        .global func_ov004_021f01cc
        .arm
func_ov004_021f01cc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa838
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x6
    bl func_ov004_021f8be8
    bl func_ov004_021fa84c
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0xc]
    bl func_ov004_021f711c
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bd4
_LIT1: .word func_ov004_021f01a0
