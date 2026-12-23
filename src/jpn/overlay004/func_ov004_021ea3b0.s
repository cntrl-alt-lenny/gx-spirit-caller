; func_ov004_021ea3b0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e7744
        .extern func_ov004_021e80cc
        .extern func_ov004_021ea224
        .extern func_ov004_021ea398
        .extern func_ov004_021feac4
        .global func_ov004_021ea3b0
        .arm
func_ov004_021ea3b0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    bl func_ov004_021e80cc
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021ea224
_LIT1: .word func_ov004_021ea398
