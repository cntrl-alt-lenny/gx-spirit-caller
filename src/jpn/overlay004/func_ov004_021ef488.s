; func_ov004_021ef488 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e709c
        .extern func_ov004_021e7744
        .extern func_ov004_021ef470
        .global func_ov004_021ef488
        .arm
func_ov004_021ef488:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e709c
    cmp r0, #0x1f
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ef470
