; func_ov004_021ec650 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e3424
        .extern func_ov004_021e7744
        .extern func_ov004_021ed88c
        .extern func_ov004_021f7668
        .extern func_ov004_021fa5bc
        .global func_ov004_021ec650
        .arm
func_ov004_021ec650:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa5bc
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e3424
    bl func_ov004_021f7668
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ed88c
