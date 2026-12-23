; func_ov004_021edbb4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220925c
        .extern data_ov004_02209274
        .extern data_ov004_0220a9d4
        .extern data_ov004_02293954
        .extern func_0208f970
        .extern func_ov004_021e38fc
        .extern func_ov004_021e3944
        .extern func_ov004_021f700c
        .extern func_ov004_021f7054
        .extern func_ov004_021fdb14
        .global func_ov004_021edbb4
        .arm
func_ov004_021edbb4:
    stmdb sp!, {lr}
    sub sp, sp, #0x34
    ldr r3, _LIT0
    add lr, sp, #0x0
    mov r2, #0xc
.L_14:
    ldrb r1, [r3], #0x1
    ldrb r0, [r3], #0x1
    subs r2, r2, #0x1
    strb r1, [lr], #0x1
    strb r0, [lr], #0x1
    bne .L_14
    ldrb r0, [r3]
    ldr ip, _LIT1
    add r3, sp, #0x19
    strb r0, [lr]
    mov r2, #0xb
.L_40:
    ldrb r1, [ip], #0x1
    ldrb r0, [ip], #0x1
    subs r2, r2, #0x1
    strb r1, [r3], #0x1
    strb r0, [r3], #0x1
    bne .L_40
    ldr r0, _LIT2
    ldr r1, _LIT3
    bl func_ov004_021e38fc
    add r0, sp, #0x0
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT4
    ldr r2, [r1]
    str r0, [r2, #0x4]
    ldr r0, [r1]
    ldr r0, [r0, #0x4]
    bl func_ov004_021f7054
    bl func_ov004_021f700c
    add r0, sp, #0x19
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT4
    ldr r2, _LIT5
    ldr r1, [r1]
    ldr lr, _LIT6
    str r0, [r1, #0x8]
    ldrh r0, [r2]
    ldr ip, _LIT7
    ldr r3, _LIT8
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [r2]
    ldrh r0, [lr]
    ldr r2, _LIT9
    ldr r1, _LIT10
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [lr]
    ldrh r0, [ip]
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
    orr r0, r0, #0x2
    strh r0, [r1]
    add sp, sp, #0x34
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02209274
_LIT1: .word data_ov004_0220925c
_LIT2: .word data_ov004_0220a9d4
_LIT3: .word func_0208f970
_LIT4: .word data_ov004_02293954
_LIT5: .word 0x04001008
_LIT6: .word 0x0400100a
_LIT7: .word 0x04000008
_LIT8: .word 0x0400000a
_LIT9: .word 0x0400000c
_LIT10: .word 0x0400000e
