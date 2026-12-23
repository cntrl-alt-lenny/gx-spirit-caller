; func_ov004_021fd220 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_ov004_021fbba8
        .extern func_ov004_021fcf58
        .extern func_ov004_021fcfa4
        .global func_ov004_021fd220
        .arm
func_ov004_021fd220:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fcf58
    ldr r0, _LIT0
    bl func_ov004_021fbba8
    ldr r0, _LIT1
    mov r1, #0x8
    ldr r0, [r0]
    strb r1, [r0, #0xa90]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fcfa4
_LIT1: .word data_ov004_02293c6c
