; func_ov004_021f28ec - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e3c34
        .extern func_ov004_021e7744
        .extern func_ov004_021f27e4
        .extern func_ov004_021f2840
        .extern func_ov004_021f8278
        .global func_ov004_021f28ec
        .arm
func_ov004_021f28ec:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f2840
    bl func_ov004_021e3c34
    bl func_ov004_021f8278
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f27e4
