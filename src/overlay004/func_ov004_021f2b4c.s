; func_ov004_021f2b4c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3e48
        .extern func_ov004_021e7958
        .extern func_ov004_021f2a44
        .extern func_ov004_021f2aa0
        .extern func_ov004_021f84d8
        .global func_ov004_021f2b4c
        .arm
func_ov004_021f2b4c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f2aa0
    bl func_ov004_021e3e48
    bl func_ov004_021f84d8
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f2a44
