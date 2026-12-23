; func_ov004_021eb03c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293924
        .extern func_ov004_021e37f8
        .extern func_ov004_021e7744
        .extern func_ov004_021eaf7c
        .extern func_ov004_021eafb8
        .global func_ov004_021eb03c
        .arm
func_ov004_021eb03c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021eafb8
    mov r0, #0x21
    bl func_ov004_021e37f8
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293924
_LIT1: .word func_ov004_021eaf7c
