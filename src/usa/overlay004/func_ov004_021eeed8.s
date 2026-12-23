; func_ov004_021eeed8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220aa5c
        .extern data_ov004_0229395c
        .extern func_0208fe34
        .extern func_ov004_021e35dc
        .extern func_ov004_021e38fc
        .extern func_ov004_021e76cc
        .extern func_ov004_021e76f4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021f2488
        .extern func_ov004_021fed98
        .extern func_ov004_021ff5d4
        .extern func_ov004_021ff6cc
        .extern func_ov004_022000b0
        .global func_ov004_021eeed8
        .arm
func_ov004_021eeed8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e35dc
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x4]
    bl func_ov004_022000b0
    mov r0, #0x0
    bl func_ov004_021fed98
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e38fc
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff5d4
    add r0, sp, #0x0
    mov r1, #0x0
    bl func_ov004_021e76cc
    ldr r0, [sp]
    mov r1, #0x1
    cmp r0, #0x3
    addge r0, r0, #0x1
    strge r0, [sp]
    mov r0, #0x2
    bl func_ov004_021e7730
    ldr r1, [sp]
    mov r0, #0x0
    add r1, r1, #0x3
    bl func_ov004_021e76f4
    ldr r0, _LIT3
    bl func_ov004_021e7744
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229395c
_LIT1: .word data_ov004_0220aa5c
_LIT2: .word func_0208fe34
_LIT3: .word func_ov004_021f2488
