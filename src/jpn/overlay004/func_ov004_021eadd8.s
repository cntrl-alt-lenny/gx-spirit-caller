; func_ov004_021eadd8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293920
        .extern func_ov004_021e3620
        .extern func_ov004_021e37f8
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021eace0
        .extern func_ov004_021ead3c
        .global func_ov004_021eadd8
        .arm
func_ov004_021eadd8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021ead3c
    mov r0, #0x13
    bl func_ov004_021e3c54
    mov r0, #0x3c
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x1b
    bl func_ov004_021e37f8
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293920
_LIT1: .word func_ov004_021eace0
