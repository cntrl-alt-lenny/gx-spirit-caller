; func_ov004_021e94e4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e37f8
        .extern func_ov004_021e7744
        .extern func_ov004_021e940c
        .extern func_ov004_021e9448
        .extern func_ov004_021f7f44
        .global func_ov004_021e94e4
        .arm
func_ov004_021e94e4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e9448
    mov r0, #0x19
    bl func_ov004_021e37f8
    bl func_ov004_021f7f44
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e940c
