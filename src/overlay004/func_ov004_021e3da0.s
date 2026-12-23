; func_ov004_021e3da0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b10
        .extern func_ov004_021e3bb8
        .extern func_ov004_021ff92c
        .global func_ov004_021e3da0
        .arm
func_ov004_021e3da0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e3bb8
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b10
