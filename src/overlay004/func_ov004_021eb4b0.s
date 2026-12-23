; func_ov004_021eb4b0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3638
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021e82f8
        .extern func_ov004_021eb494
        .global func_ov004_021eb4b0
        .arm
func_ov004_021eb4b0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e36b0
    mvn r1, #0x1
    cmp r0, r1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e82f8
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e3638
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021eb494
