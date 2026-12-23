; func_ov004_021ef80c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220acd4
        .extern data_ov004_0220ace8
        .extern data_ov004_0220ad00
        .extern data_ov004_0220ad18
        .extern func_0208f7e8
        .extern func_0208fb28
        .extern func_0208ff1c
        .extern func_0208ffec
        .extern func_ov004_021e3b10
        .global func_ov004_021ef80c
        .arm
func_ov004_021ef80c:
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
    ldr r0, _LIT6
    ldr r1, _LIT7
    bl func_ov004_021e3b10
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
_LIT0: .word data_ov004_0220acd4
_LIT1: .word func_0208ff1c
_LIT2: .word data_ov004_0220ace8
_LIT3: .word func_0208f7e8
_LIT4: .word data_ov004_0220ad00
_LIT5: .word func_0208ffec
_LIT6: .word data_ov004_0220ad18
_LIT7: .word func_0208fb28
_LIT8: .word 0x04001008
_LIT9: .word 0x0400100a
_LIT10: .word 0x04000008
_LIT11: .word 0x0400000a
_LIT12: .word 0x0400000c
