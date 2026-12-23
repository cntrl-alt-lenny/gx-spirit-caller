; func_ov004_021ed88c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021ed20c
        .extern func_ov004_021ed348
        .extern func_ov004_021ed608
        .global func_ov004_021ed88c
        .arm
func_ov004_021ed88c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ed608
    bl func_ov004_021ed348
    bl func_ov004_021ed20c
    add sp, sp, #0x4
    ldmia sp!, {pc}
