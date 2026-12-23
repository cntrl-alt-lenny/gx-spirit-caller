; func_ov004_02200184 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ca8
        .extern data_ov004_02293cac
        .extern func_020905a8
        .extern func_02090624
        .extern func_0209065c
        .extern func_02090728
        .extern func_020907b4
        .extern func_02093790
        .extern func_ov004_0220010c
        .global func_ov004_02200184
        .arm
func_ov004_02200184:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r2, [r0]
    ldr r0, _LIT2
    str r2, [r1]
    bl func_0209065c
    mov r0, #0x1
    bl func_02090624
    mov r0, #0x1
    bl func_02090728
    ldr r2, _LIT3
    ldr r1, _LIT4
    str r0, [r2]
    mov r0, #0x1
    bl func_020907b4
    mov r0, #0x1
    bl func_020905a8
    ldr r2, _LIT5
    mov r0, #0x1
    ldrh r1, [r2]
    strh r0, [r2]
    bl func_02093790
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04000210
_LIT1: .word data_ov004_02293cac
_LIT2: .word 0x00040018
_LIT3: .word data_ov004_02293ca8
_LIT4: .word func_ov004_0220010c
_LIT5: .word 0x04000208
