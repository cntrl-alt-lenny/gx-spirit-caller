; func_ov004_021eff6c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293974
        .extern func_ov004_021e7744
        .extern func_ov004_021eff40
        .extern func_ov004_021f6ebc
        .extern func_ov004_021f8988
        .extern func_ov004_021fa5d8
        .extern func_ov004_021fa5ec
        .global func_ov004_021eff6c
        .arm
func_ov004_021eff6c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa5d8
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x6
    bl func_ov004_021f8988
    bl func_ov004_021fa5ec
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0xc]
    bl func_ov004_021f6ebc
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293974
_LIT1: .word func_ov004_021eff40
