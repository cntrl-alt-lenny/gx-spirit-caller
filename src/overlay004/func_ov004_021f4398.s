; func_ov004_021f4398 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3638
        .extern func_ov004_021e7958
        .extern func_ov004_021f4d74
        .extern func_ov004_021fa81c
        .global func_ov004_021f4398
        .arm
func_ov004_021f4398:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa81c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e3638
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f4d74
