; func_ov004_021ee7f4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220aa04
        .extern data_ov004_0220aa18
        .extern data_ov004_0220aa30
        .extern data_ov004_0220aa48
        .extern func_0208f700
        .extern func_0208fa40
        .extern func_0208fe34
        .extern func_0208ff04
        .extern func_ov004_021e38fc
        .global func_ov004_021ee7f4
        .arm
func_ov004_021ee7f4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, _LIT1
    bl func_ov004_021e38fc
    ldr r0, _LIT2
    ldr r1, _LIT3
    bl func_ov004_021e38fc
    ldr r0, _LIT4
    ldr r1, _LIT5
    bl func_ov004_021e38fc
    ldr r0, _LIT6
    ldr r1, _LIT7
    bl func_ov004_021e38fc
    ldr r1, _LIT8
    ldr ip, _LIT9
    ldrh r0, [r1]
    ldr r3, _LIT10
    ldr r2, _LIT11
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r1]
    ldrh r0, [ip]
    ldr r1, _LIT12
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [ip]
    ldrh r0, [r3]
    bic r0, r0, #0x3
    orr r0, r0, #0x2
    strh r0, [r3]
    ldrh r0, [r2]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r2]
    ldrh r0, [r1]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r1]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0220aa04
_LIT1: .word func_0208fe34
_LIT2: .word data_ov004_0220aa18
_LIT3: .word func_0208f700
_LIT4: .word data_ov004_0220aa30
_LIT5: .word func_0208ff04
_LIT6: .word data_ov004_0220aa48
_LIT7: .word func_0208fa40
_LIT8: .word 0x04001008
_LIT9: .word 0x0400100a
_LIT10: .word 0x04000008
_LIT11: .word 0x0400000a
_LIT12: .word 0x0400000c
