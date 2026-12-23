; func_ov004_021f4b30 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e3424
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021f4b14
        .extern func_ov004_021f8f3c
        .global func_ov004_021f4b30
        .arm
func_ov004_021f4b30:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    mvn r1, #0x1
    cmp r0, r1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021f8f3c
    cmp r0, #0x1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e3424
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f4b14
