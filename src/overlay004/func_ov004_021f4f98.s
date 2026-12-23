; func_ov004_021f4f98 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209704
        .extern data_ov004_0220af00
        .extern data_ov004_0220af14
        .extern data_ov004_0220af2c
        .extern data_ov004_0220af44
        .extern data_ov004_02293bf4
        .extern func_0208f7e8
        .extern func_0208fb28
        .extern func_0208ff1c
        .extern func_0208ffec
        .extern func_ov004_021e3b10
        .extern func_ov004_021e3b58
        .extern func_ov004_021fdd74
        .extern func_ov004_021ff890
        .global func_ov004_021f4f98
        .arm
func_ov004_021f4f98:
    stmdb sp!, {lr}
    sub sp, sp, #0x1c
    ldr ip, _LIT0
    add r3, sp, #0x0
    mov r2, #0xb
.L_14:
    ldrb r1, [ip], #0x1
    ldrb r0, [ip], #0x1
    subs r2, r2, #0x1
    strb r1, [r3], #0x1
    strb r0, [r3], #0x1
    bne .L_14
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e3b10
    ldr r0, _LIT3
    ldr r1, _LIT4
    bl func_ov004_021e3b10
    ldr r0, _LIT5
    ldr r1, _LIT6
    bl func_ov004_021e3b10
    ldr r0, _LIT7
    ldr r1, _LIT8
    bl func_ov004_021e3b10
    add r0, sp, #0x0
    bl func_ov004_021e3b58
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdd74
    ldr r2, _LIT9
    mov r1, #0x10
    ldr r2, [r2]
    str r0, [r2]
    mov r0, #0x1
    bl func_ov004_021ff890
    ldr ip, _LIT10
    ldr r3, _LIT11
    ldrh r0, [ip]
    ldr r2, _LIT12
    ldr r1, _LIT13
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
    add sp, sp, #0x1c
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02209704
_LIT1: .word data_ov004_0220af00
_LIT2: .word func_0208ff1c
_LIT3: .word data_ov004_0220af14
_LIT4: .word func_0208f7e8
_LIT5: .word data_ov004_0220af2c
_LIT6: .word func_0208ffec
_LIT7: .word data_ov004_0220af44
_LIT8: .word func_0208fb28
_LIT9: .word data_ov004_02293bf4
_LIT10: .word 0x04001008
_LIT11: .word 0x0400100a
_LIT12: .word 0x0400000a
_LIT13: .word 0x0400000c
