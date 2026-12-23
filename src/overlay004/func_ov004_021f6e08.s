; func_ov004_021f6e08 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c18
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021f6de0
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .global func_ov004_021f6e08
        .arm
func_ov004_021f6e08:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e36b0
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    mov r1, #0x2
    strb r1, [r0]
    bl func_ov004_021f8b84
    mov r0, #0x7
    bl func_ov004_021f8be8
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c18
_LIT1: .word func_ov004_021f6de0
