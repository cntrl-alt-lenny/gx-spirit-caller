; func_ov004_021e8598 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a698
        .extern data_ov004_0220a6b0
        .extern data_ov004_0220a6c0
        .extern data_ov004_0220a6d4
        .extern data_ov004_0220a6e8
        .extern data_ov004_0220a6fc
        .extern data_ov004_0220a710
        .extern data_ov004_0220a728
        .extern data_ov004_0220a740
        .extern data_ov004_0220a758
        .extern data_ov004_0220a770
        .extern data_ov004_0220a788
        .extern data_ov004_0220a7a0
        .extern data_ov004_0220a7b4
        .extern data_ov004_022938fc
        .extern func_0208f700
        .extern func_0208f768
        .extern func_0208faa8
        .extern func_0208fc48
        .extern func_0208fca8
        .extern func_0208fdcc
        .extern func_0208fe34
        .extern func_0208fe9c
        .extern func_0208ff04
        .extern func_ov004_021e36fc
        .extern func_ov004_021e38fc
        .extern func_ov004_021e3944
        .extern func_ov004_021e3bac
        .extern func_ov004_021e3cc4
        .extern func_ov004_021e7684
        .extern func_ov004_021e76a4
        .extern func_ov004_021e76bc
        .extern func_ov004_021e7744
        .extern func_ov004_021e7d3c
        .extern func_ov004_021e7db4
        .extern func_ov004_021e8554
        .extern func_ov004_021f88c8
        .extern func_ov004_021fe684
        .extern func_ov004_021ff630
        .global func_ov004_021e8598
        .arm
func_ov004_021e8598:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021f88c8
    bl func_ov004_021e7db4
    bl func_ov004_021e3bac
    bl func_ov004_021e3cc4
    bl func_ov004_021e36fc
    bl func_ov004_021e76bc
    cmp r0, #0x1
    bne .L_4c
    mov r0, #0x2
    bl func_ov004_021e7684
    cmp r0, #0x0
    beq .L_4c
    ldr r0, _LIT0
    bl func_ov004_021e7d3c
    ldr r1, _LIT1
    str r0, [r1]
    b .L_64
.L_4c:
    bl func_ov004_021e76bc
    ldr r1, _LIT2
    ldr r0, [r1, r0, lsl #0x2]
    bl func_ov004_021e7d3c
    ldr r1, _LIT1
    str r0, [r1]
.L_64:
    ldr r0, _LIT3
    bl func_ov004_021e3944
    mov r1, r0
    mov r0, #0x1
    bl func_ov004_021fe684
    ldr r0, _LIT4
    bl func_ov004_021e3944
    mov r1, r0
    mov r0, #0x0
    bl func_ov004_021fe684
    ldr r0, _LIT5
    ldr r1, _LIT6
    bl func_ov004_021e38fc
    ldr r0, _LIT7
    ldr r1, _LIT8
    bl func_ov004_021e38fc
    ldr r0, _LIT9
    ldr r1, _LIT10
    bl func_ov004_021e38fc
    ldr r0, _LIT11
    ldr r1, _LIT12
    bl func_ov004_021e38fc
    ldr r0, _LIT13
    ldr r1, _LIT14
    bl func_ov004_021e38fc
    ldr r0, _LIT15
    ldr r1, _LIT16
    bl func_ov004_021e38fc
    ldr r0, _LIT17
    ldr r1, _LIT18
    bl func_ov004_021e38fc
    ldr r0, _LIT19
    ldr r1, _LIT20
    bl func_ov004_021e38fc
    bl func_ov004_021e76a4
    cmp r0, #0x0
    beq .L_104
    cmp r0, #0x1
    beq .L_114
    b .L_120
.L_104:
    ldr r0, _LIT21
    ldr r1, _LIT22
    bl func_ov004_021e38fc
    b .L_120
.L_114:
    ldr r0, _LIT23
    ldr r1, _LIT22
    bl func_ov004_021e38fc
.L_120:
    ldr ip, _LIT24
    ldr r3, _LIT25
    ldrh r2, [ip]
    mov r0, #0x1
    mov r1, #0x2
    bic r2, r2, #0x3
    orr r2, r2, #0x3
    strh r2, [ip]
    ldrh r2, [r3]
    bic r2, r2, #0x3
    orr r2, r2, #0x3
    strh r2, [r3]
    ldrh r2, [r3]
    bic r2, r2, #0x3
    orr r2, r2, #0x3
    strh r2, [r3]
    bl func_ov004_021ff630
    mov r0, #0x0
    mov r1, #0x2
    bl func_ov004_021ff630
    ldr r0, _LIT26
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0220a6b0
_LIT1: .word data_ov004_022938fc
_LIT2: .word data_ov004_0220a698
_LIT3: .word data_ov004_0220a6c0
_LIT4: .word data_ov004_0220a6d4
_LIT5: .word data_ov004_0220a6e8
_LIT6: .word func_0208f768
_LIT7: .word data_ov004_0220a6fc
_LIT8: .word func_0208fe9c
_LIT9: .word data_ov004_0220a710
_LIT10: .word func_0208fc48
_LIT11: .word data_ov004_0220a728
_LIT12: .word func_0208fdcc
_LIT13: .word data_ov004_0220a740
_LIT14: .word func_0208f700
_LIT15: .word data_ov004_0220a758
_LIT16: .word func_0208ff04
_LIT17: .word data_ov004_0220a770
_LIT18: .word func_0208fca8
_LIT19: .word data_ov004_0220a788
_LIT20: .word func_0208fe34
_LIT21: .word data_ov004_0220a7a0
_LIT22: .word func_0208faa8
_LIT23: .word data_ov004_0220a7b4
_LIT24: .word 0x0400100a
_LIT25: .word 0x0400000a
_LIT26: .word func_ov004_021e8554
