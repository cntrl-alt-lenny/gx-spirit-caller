; func_ov004_021ec510 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220abdc
        .extern data_ov004_0220abf4
        .extern data_ov004_0220ac0c
        .extern func_0208f7e8
        .extern func_0208fb28
        .extern func_0208ffec
        .extern func_ov004_021e3b10
        .global func_ov004_021ec510
        .arm
func_ov004_021ec510:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, _LIT1
    bl func_ov004_021e3b10
    ldr r0, _LIT2
    ldr r1, _LIT3
    bl func_ov004_021e3b10
    ldr r0, _LIT4
    ldr r1, _LIT5
    bl func_ov004_021e3b10
    ldr r1, _LIT6
    ldr ip, _LIT7
    ldrh r0, [r1]
    ldr r3, _LIT8
    ldr r2, _LIT9
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r1]
    ldrh r0, [ip]
    ldr r1, _LIT10
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [ip]
    ldrh r0, [r3]
    bic r0, r0, #0x3
    orr r0, r0, #0x3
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
_LIT0: .word data_ov004_0220abdc
_LIT1: .word func_0208f7e8
_LIT2: .word data_ov004_0220abf4
_LIT3: .word func_0208ffec
_LIT4: .word data_ov004_0220ac0c
_LIT5: .word func_0208fb28
_LIT6: .word 0x04001008
_LIT7: .word 0x0400100a
_LIT8: .word 0x04000008
_LIT9: .word 0x0400000a
_LIT10: .word 0x0400000c
