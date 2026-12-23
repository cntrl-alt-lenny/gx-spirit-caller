; func_ov004_021f3780 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293be0
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e3e48
        .extern func_ov004_021e7958
        .extern func_ov004_021f36a8
        .extern func_ov004_021f36e4
        .extern func_ov004_021f8be8
        .global func_ov004_021f3780
        .arm
func_ov004_021f3780:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f36e4
    bl func_ov004_021e3e48
    mov r0, #0x26
    bl func_ov004_021e3a0c
    mov r0, #0x10
    bl func_ov004_021f8be8
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293be0
_LIT1: .word func_ov004_021f36a8
