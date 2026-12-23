; func_ov004_021f6ba8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939b8
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021f6b80
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .global func_ov004_021f6ba8
        .arm
func_ov004_021f6ba8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e349c
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    mov r1, #0x2
    strb r1, [r0]
    bl func_ov004_021f8924
    mov r0, #0x7
    bl func_ov004_021f8988
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939b8
_LIT1: .word func_ov004_021f6b80
