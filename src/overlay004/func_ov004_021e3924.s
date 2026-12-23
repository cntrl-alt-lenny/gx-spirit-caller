; func_ov004_021e3924 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02208fc0
        .extern func_ov004_021e78d0
        .global func_ov004_021e3924
        .arm
func_ov004_021e3924:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e78d0
    ldr r1, _LIT0
    ldr r0, [r1, r0, lsl #0x2]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02208fc0
