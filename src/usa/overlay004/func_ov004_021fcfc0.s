; func_ov004_021fcfc0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a0c
        .extern func_ov004_021fb948
        .extern func_ov004_021fccf8
        .extern func_ov004_021fcd44
        .global func_ov004_021fcfc0
        .arm
func_ov004_021fcfc0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fccf8
    ldr r0, _LIT0
    bl func_ov004_021fb948
    ldr r0, _LIT1
    mov r1, #0x8
    ldr r0, [r0]
    strb r1, [r0, #0xa90]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021fcd44
_LIT1: .word data_ov004_02293a0c
