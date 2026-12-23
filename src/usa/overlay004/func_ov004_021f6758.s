; func_ov004_021f6758 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939b4
        .extern func_ov004_021e3620
        .extern func_ov004_021e37f8
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c54
        .extern func_ov004_021e7744
        .extern func_ov004_021f6638
        .extern func_ov004_021f6694
        .global func_ov004_021f6758
        .arm
func_ov004_021f6758:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f6694
    mov r0, #0x8
    bl func_ov004_021e3c54
    mov r0, #0x38
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
    mov r0, #0x1
    bl func_ov004_021e38ac
    mov r0, #0x27
    bl func_ov004_021e37f8
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939b4
_LIT1: .word func_ov004_021f6638
