; func_ov004_021ee940 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e5ba8
        .extern func_ov004_021e7958
        .extern func_ov004_021ee928
        .global func_ov004_021ee940
        .arm
func_ov004_021ee940:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e5ba8
    cmp r0, #0xff
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ee928
