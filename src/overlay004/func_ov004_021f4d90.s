; func_ov004_021f4d90 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3638
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021f4d74
        .extern func_ov004_021f919c
        .global func_ov004_021f4d90
        .arm
func_ov004_021f4d90:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e36b0
    mvn r1, #0x1
    cmp r0, r1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021f919c
    cmp r0, #0x1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e3638
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f4d74
