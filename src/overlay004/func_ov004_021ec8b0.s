; func_ov004_021ec8b0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3638
        .extern func_ov004_021e7958
        .extern func_ov004_021edaec
        .extern func_ov004_021f78c8
        .extern func_ov004_021fa81c
        .global func_ov004_021ec8b0
        .arm
func_ov004_021ec8b0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa81c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e3638
    bl func_ov004_021f78c8
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021edaec
