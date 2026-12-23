; func_ov004_021ef6e8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e72b0
        .extern func_ov004_021e7958
        .extern func_ov004_021ef6d0
        .global func_ov004_021ef6e8
        .arm
func_ov004_021ef6e8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e72b0
    cmp r0, #0x1f
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ef6d0
