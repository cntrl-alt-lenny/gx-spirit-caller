; func_ov004_021fff24 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a48
        .extern data_ov004_02293a4c
        .extern func_020904c0
        .extern func_0209053c
        .extern func_02090574
        .extern func_02090640
        .extern func_020906cc
        .extern func_020936a8
        .extern func_ov004_021ffeac
        .global func_ov004_021fff24
        .arm
func_ov004_021fff24:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r2, [r0]
    ldr r0, _LIT2
    str r2, [r1]
    bl func_02090574
    mov r0, #0x1
    bl func_0209053c
    mov r0, #0x1
    bl func_02090640
    ldr r2, _LIT3
    ldr r1, _LIT4
    str r0, [r2]
    mov r0, #0x1
    bl func_020906cc
    mov r0, #0x1
    bl func_020904c0
    ldr r2, _LIT5
    mov r0, #0x1
    ldrh r1, [r2]
    strh r0, [r2]
    bl func_020936a8
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04000210
_LIT1: .word data_ov004_02293a4c
_LIT2: .word 0x00040018
_LIT3: .word data_ov004_02293a48
_LIT4: .word func_ov004_021ffeac
_LIT5: .word 0x04000208
