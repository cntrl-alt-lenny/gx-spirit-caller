; func_ov004_021e920c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293908
        .extern func_ov004_021e3620
        .extern func_ov004_021e37f8
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021e9114
        .extern func_ov004_021e9170
        .global func_ov004_021e920c
        .arm
func_ov004_021e920c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021e9170
    mov r0, #0x12
    bl func_ov004_021e3c54
    mov r0, #0x3b
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x17
    bl func_ov004_021e37f8
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293908
_LIT1: .word func_ov004_021e9114
