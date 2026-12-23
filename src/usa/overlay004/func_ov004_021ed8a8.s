; func_ov004_021ed8a8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e3424
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021ed88c
        .global func_ov004_021ed8a8
        .arm
func_ov004_021ed8a8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    mvn r1, #0x1
    cmp r0, r1
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e3424
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ed88c
