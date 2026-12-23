; func_ov004_021e8c48 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022091b8
        .extern data_ov004_0220a7c8
        .extern data_ov004_0220a7e0
        .extern data_ov004_0220a7f8
        .extern data_ov004_02293904
        .extern func_0208f700
        .extern func_0208fa40
        .extern func_0208ff04
        .extern func_ov004_021e38fc
        .extern func_ov004_021e3944
        .extern func_ov004_021fdb14
        .global func_ov004_021e8c48
        .arm
func_ov004_021e8c48:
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
    bl func_ov004_021e38fc
    ldr r0, _LIT3
    ldr r1, _LIT4
    bl func_ov004_021e38fc
    ldr r0, _LIT5
    ldr r1, _LIT6
    bl func_ov004_021e38fc
    add r0, sp, #0x0
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT7
    ldr ip, _LIT8
    str r0, [r1]
    ldrh r0, [ip]
    ldr r3, _LIT9
    ldr r2, _LIT10
    bic r0, r0, #0x3
    orr r0, r0, #0x3
    strh r0, [ip]
    ldrh r0, [r3]
    ldr r1, _LIT11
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
_LIT0: .word data_ov004_022091b8
_LIT1: .word data_ov004_0220a7c8
_LIT2: .word func_0208f700
_LIT3: .word data_ov004_0220a7e0
_LIT4: .word func_0208ff04
_LIT5: .word data_ov004_0220a7f8
_LIT6: .word func_0208fa40
_LIT7: .word data_ov004_02293904
_LIT8: .word 0x04001008
_LIT9: .word 0x0400100a
_LIT10: .word 0x0400000a
_LIT11: .word 0x0400000c
