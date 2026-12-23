; func_ov004_021e9f94 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022091e8
        .extern data_ov004_02209200
        .extern data_ov004_0220a8d4
        .extern data_ov004_0220a8ec
        .extern data_ov004_02293914
        .extern func_020445c0
        .extern func_0208f700
        .extern func_0208fa40
        .extern func_0208ff04
        .extern func_0209281c
        .extern func_02094688
        .extern func_ov004_021e38fc
        .extern func_ov004_021e3944
        .extern func_ov004_021fdad8
        .extern func_ov004_021fdb14
        .global func_ov004_021e9f94
        .arm
func_ov004_021e9f94:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x48
    ldr r4, _LIT0
    add r3, sp, #0x0
    mov r2, #0xb
.L_14:
    ldrb r1, [r4], #0x1
    ldrb r0, [r4], #0x1
    subs r2, r2, #0x1
    strb r1, [r3], #0x1
    strb r0, [r3], #0x1
    bne .L_14
    ldr r4, _LIT1
    add r3, sp, #0x16
    mov r2, #0xb
.L_38:
    ldrb r1, [r4], #0x1
    ldrb r0, [r4], #0x1
    subs r2, r2, #0x1
    strb r1, [r3], #0x1
    strb r0, [r3], #0x1
    bne .L_38
    ldrb r2, [r4]
    ldr r0, _LIT2
    ldr r1, _LIT3
    strb r2, [r3]
    bl func_ov004_021e38fc
    ldr r0, _LIT4
    ldr r1, _LIT5
    bl func_ov004_021e38fc
    add r0, sp, #0x16
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    ldr r1, _LIT6
    str r0, [r1]
    add r0, sp, #0x0
    bl func_ov004_021e3944
    mov r1, #0x0
    mov r2, #0x4
    bl func_ov004_021fdb14
    mov r5, r0
    add r0, sp, #0x30
    bl func_020445c0
    ldr r1, [sp, #0x30]
    ldr r0, [sp, #0x34]
    mov r6, #0x0
    cmp r0, r6
    cmpeq r1, r6
    bne .L_f4
    add r8, r5, #0xc0
    add r7, r5, #0x40
    mov r4, #0x20
.L_d0:
    mov r0, r8
    mov r1, r7
    mov r2, r4
    bl func_02094688
    add r6, r6, #0x1
    cmp r6, #0x2
    add r8, r8, #0x20
    add r7, r7, #0x20
    blt .L_d0
.L_f4:
    mov r0, r5
    mov r1, #0x200
    bl func_0209281c
    mov r0, r5
    mov r1, #0x0
    mov r2, #0x200
    bl func_0208ff04
    mov r0, r5
    bl func_ov004_021fdad8
    ldr ip, _LIT7
    ldr r3, _LIT8
    ldrh r0, [ip]
    ldr r2, _LIT9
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
    add sp, sp, #0x48
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022091e8
_LIT1: .word data_ov004_02209200
_LIT2: .word data_ov004_0220a8d4
_LIT3: .word func_0208f700
_LIT4: .word data_ov004_0220a8ec
_LIT5: .word func_0208fa40
_LIT6: .word data_ov004_02293914
_LIT7: .word 0x04001008
_LIT8: .word 0x0400100a
_LIT9: .word 0x0400000a
_LIT10: .word 0x0400000c
