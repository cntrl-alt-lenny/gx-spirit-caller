; func_ov004_021eb438 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293928
        .extern func_ov004_021e3620
        .extern func_ov004_021e37f8
        .extern func_ov004_021e7744
        .extern func_ov004_021eb32c
        .extern func_ov004_021eb39c
        .global func_ov004_021eb438
        .arm
func_ov004_021eb438:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021eb39c
    mov r0, #0x20
    bl func_ov004_021e37f8
    mov r0, #0x3c
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    ldr r1, _LIT0
    strb r0, [r1]
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293928
_LIT1: .word func_ov004_021eb32c
