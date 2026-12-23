; func_ov004_021fef2c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022097e4
        .extern data_ov004_022097e8
        .extern data_ov004_022097ea
        .extern data_ov004_02293a24
        .extern func_02080588
        .extern func_020806d0
        .extern func_0208e118
        .extern func_0208e138
        .extern func_ov004_021fec14
        .extern func_ov004_021fee54
        .extern func_ov004_021ff740
        .extern func_ov004_02200900
        .global func_ov004_021fef2c
        .arm
func_ov004_021fef2c:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x10
    mov r8, r0
    ldr r0, _LIT0
    ldr r3, _LIT1
    mov r4, r8, lsl #0x2
    ldr r2, _LIT2
    ldrh r5, [r3, r4]
    ldrh r4, [r2, r4]
    ldr r3, [r0]
    ldr r0, _LIT3
    mul r2, r4, r5
    mov r7, r1
    add r1, r3, r0
    mov r0, #0x38
    mla r6, r8, r0, r1
    mov r0, r2, lsl #0x5
    mov r1, #0x20
    bl func_ov004_021ff740
    str r0, [r6, #0x30]
    cmp r8, #0x1
    bne .L_7c
    ldr r1, _LIT4
    ldrh r0, [r1]
    bic r0, r0, #0x40
    strh r0, [r1]
    ldrh r0, [r1]
    and r0, r0, #0x43
    orr r0, r0, #0xc00
    strh r0, [r1]
    b .L_9c
.L_7c:
    ldr r1, _LIT5
    ldrh r0, [r1]
    bic r0, r0, #0x40
    strh r0, [r1]
    ldrh r0, [r1]
    and r0, r0, #0x43
    orr r0, r0, #0xc00
    strh r0, [r1]
.L_9c:
    mov r0, #0x4
    str r0, [sp]
    ldr r1, [r6, #0x30]
    mov r0, r6
    mov r2, r4
    mov r3, r5
    bl func_020806d0
    ldr r1, _LIT0
    mov r0, #0xc
    ldr r2, [r1]
    mov r1, #0x1
    mla r0, r7, r0, r2
    str r6, [r6, #0x20]
    str r0, [r6, #0x24]
    str r1, [r6, #0x28]
    str r1, [r6, #0x2c]
    cmp r8, #0x1
    bne .L_ec
    bl func_0208e118
    b .L_f0
.L_ec:
    bl func_0208e138
.L_f0:
    mov r3, #0x0
    str r3, [sp]
    mov r2, #0x20
    ldr r1, _LIT6
    str r2, [sp, #0x4]
    mov r2, r8, lsl #0x1
    ldrh r7, [r1, r2]
    mov r1, r4
    mov r2, r5
    str r7, [sp, #0x8]
    mov r4, #0xf
    str r4, [sp, #0xc]
    bl func_02080588
    mov r0, r6
    mov r1, #0x0
    bl func_ov004_021fec14
    ldr r1, _LIT0
    ldr r0, _LIT7
    ldr r2, [r1]
    ldr r1, _LIT8
    add r0, r2, r0
    add r2, r0, r8
    mov r0, #0x1
    mov r3, #0xc8
    bl func_ov004_02200900
    str r0, [r6, #0x34]
    mov r0, r6
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293a24
_LIT1: .word data_ov004_022097ea
_LIT2: .word data_ov004_022097e8
_LIT3: .word 0x00000718
_LIT4: .word 0x04001008
_LIT5: .word 0x04000008
_LIT6: .word data_ov004_022097e4
_LIT7: .word 0x00000794
_LIT8: .word func_ov004_021fee54
