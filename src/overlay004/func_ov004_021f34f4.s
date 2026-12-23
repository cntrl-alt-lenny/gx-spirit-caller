; func_ov004_021f34f4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bdc
        .extern func_ov004_021e3030
        .extern func_ov004_021e3a0c
        .extern func_ov004_021e3e48
        .extern func_ov004_021e7958
        .extern func_ov004_021f341c
        .extern func_ov004_021f3458
        .global func_ov004_021f34f4
        .arm
func_ov004_021f34f4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f3458
    bl func_ov004_021e3e48
    mov r0, #0x2a
    bl func_ov004_021e3a0c
    mov r0, #0x2
    bl func_ov004_021e3030
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bdc
_LIT1: .word func_ov004_021f341c
