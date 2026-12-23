; func_ov004_021f2b94 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021f2b6c
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .global func_ov004_021f2b94
        .arm
func_ov004_021f2b94:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021f8924
    mov r0, #0x7
    bl func_ov004_021f8988
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f2b6c
