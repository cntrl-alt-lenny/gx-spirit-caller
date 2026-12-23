; func_ov004_021e9598 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e9534
        .extern func_ov004_021e9568
        .extern func_ov004_021e956c
        .global func_ov004_021e9598
        .arm
func_ov004_021e9598:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e956c
    bl func_ov004_021e9568
    bl func_ov004_021e9534
    add sp, sp, #0x4
    ldmia sp!, {pc}
