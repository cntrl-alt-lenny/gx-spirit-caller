; func_ov004_021e857c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b58
        .extern func_02093bfc
        .extern func_ov004_021df188
        .extern func_ov004_021ff92c
        .global func_ov004_021e857c
        .arm
func_ov004_021e857c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021df188
    cmp r0, #0x1
    beq .L_18
    bl func_02093bfc
.L_18:
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b58
