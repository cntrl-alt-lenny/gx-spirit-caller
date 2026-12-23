; func_ov004_021f2750 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e7744
        .extern func_ov004_021f2704
        .extern func_ov004_021f2748
        .extern func_ov004_021f274c
        .extern func_ov004_021fa5bc
        .global func_ov004_021f2750
        .arm
func_ov004_021f2750:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f274c
    bl func_ov004_021f2748
    bl func_ov004_021fa5bc
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f2704
