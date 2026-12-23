; func_ov004_021ef138 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220acbc
        .extern data_ov004_02293bbc
        .extern func_0208ff1c
        .extern func_ov004_021e37f0
        .extern func_ov004_021e3b10
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7908
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021f26e8
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .extern func_ov004_021ff92c
        .extern func_ov004_02200310
        .global func_ov004_021ef138
        .arm
func_ov004_021ef138:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e37f0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x4]
    bl func_ov004_02200310
    mov r0, #0x0
    bl func_ov004_021feff8
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e3b10
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    add r0, sp, #0x0
    mov r1, #0x0
    bl func_ov004_021e78e0
    ldr r0, [sp]
    mov r1, #0x1
    cmp r0, #0x3
    addge r0, r0, #0x1
    strge r0, [sp]
    mov r0, #0x2
    bl func_ov004_021e7944
    ldr r1, [sp]
    mov r0, #0x0
    add r1, r1, #0x3
    bl func_ov004_021e7908
    ldr r0, _LIT3
    bl func_ov004_021e7958
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bbc
_LIT1: .word data_ov004_0220acbc
_LIT2: .word func_0208ff1c
_LIT3: .word func_ov004_021f26e8
