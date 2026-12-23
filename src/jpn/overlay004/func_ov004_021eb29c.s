; func_ov004_021eb29c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e3424
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021e80e4
        .extern func_ov004_021eb280
        .global func_ov004_021eb29c
        .arm
func_ov004_021eb29c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    mvn r1, #0x1
    cmp r0, r1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e80e4
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e3424
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021eb280
