; func_ov004_021faf30 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022939e8
        .extern func_020a1b54
        .extern func_020a374c
        .extern func_ov004_021fabc0
        .global func_ov004_021faf30
        .arm
func_ov004_021faf30:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x4
    mov r8, #0x0
    mov r9, #0x1
    ldr r4, _LIT0
    mov r6, r9
    mov r5, #0x3
.L_1c:
    ldr r0, [r4]
    mov r7, r6, lsl r9
    ldrh r0, [r0, #0xa]
    ands r0, r0, r7
    beq .L_c8
    mov r0, r9
    mov r1, r5
    bl func_020a1b54
    cmp r0, #0x0
    orrne r0, r8, r7
    movne r0, r0, lsl #0x10
    movne r8, r0, lsr #0x10
    bne .L_c8
    mvn r0, r7
    mov r7, r0, lsl #0x10
    bl OS_DisableIrq
    ldr r2, [r4]
    ldrh r1, [r2, #0x2]
    and r1, r1, r7, lsr #0x10
    strh r1, [r2, #0x2]
    ldr r2, [r4]
    ldrh r1, [r2, #0x4]
    and r1, r1, r7, lsr #0x10
    strh r1, [r2, #0x4]
    ldr r2, [r4]
    ldrh r1, [r2, #0x6]
    and r1, r1, r7, lsr #0x10
    strh r1, [r2, #0x6]
    ldr r2, [r4]
    ldrh r1, [r2, #0x8]
    and r1, r1, r7, lsr #0x10
    strh r1, [r2, #0x8]
    ldr r2, [r4]
    ldrh r1, [r2, #0xa]
    and r1, r1, r7, lsr #0x10
    strh r1, [r2, #0xa]
    ldr r2, [r4]
    ldrh r1, [r2, #0xc]
    and r1, r1, r7, lsr #0x10
    strh r1, [r2, #0xc]
    bl OS_RestoreIrq
    mov r0, r9
    bl func_020a374c
.L_c8:
    add r0, r9, #0x1
    mov r0, r0, lsl #0x10
    mov r9, r0, lsr #0x10
    cmp r9, #0x10
    bcc .L_1c
    cmp r8, #0x0
    bne .L_f4
    mov r0, #0x7
    bl func_ov004_021fabc0
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
.L_f4:
    mov r0, #0x4
    bl func_ov004_021fabc0
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov004_022939e8
