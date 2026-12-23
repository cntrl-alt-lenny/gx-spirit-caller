; func_ov004_021ec6bc - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209250
        .extern data_ov004_02293954
        .extern func_ov004_021f6f18
        .global func_ov004_021ec6bc
        .arm
func_ov004_021ec6bc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb r1, [r1]
    ldr r0, [r0]
    strb r1, [sp]
    ldrb r1, [sp]
    ldr r0, [r0, #0x8]
    mov r2, r1
    bl func_ov004_021f6f18
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02209250
_LIT1: .word data_ov004_02293954
