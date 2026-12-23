; func_ov004_021fb304 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_02293c48
        .extern func_020a3840
        .extern func_ov004_021fae20
        .extern func_ov004_021fb3f0
        .global func_ov004_021fb304
        .arm
func_ov004_021fb304:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov r0, #0x3
    bl func_ov004_021fae20
    mov r5, #0x1
    ldr r7, _LIT0
    mov r4, r5
.L_1c:
    ldr r1, [r7]
    mov r2, r4, lsl r5
    ldrh r0, [r1, #0x2]
    ands r0, r0, r2
    beq .L_cc
    ldrh r0, [r1, #0x4]
    ands r0, r0, r2
    bne .L_cc
    ldrh r0, [r1, #0x6]
    ands r0, r0, r2
    bne .L_c4
    mvn r0, r2
    mov r6, r0, lsl #0x10
    bl OS_DisableIrq
    ldr r2, [r7]
    ldrh r1, [r2, #0x2]
    and r1, r1, r6, lsr #0x10
    strh r1, [r2, #0x2]
    ldr r2, [r7]
    ldrh r1, [r2, #0x4]
    and r1, r1, r6, lsr #0x10
    strh r1, [r2, #0x4]
    ldr r2, [r7]
    ldrh r1, [r2, #0x6]
    and r1, r1, r6, lsr #0x10
    strh r1, [r2, #0x6]
    ldr r2, [r7]
    ldrh r1, [r2, #0x8]
    and r1, r1, r6, lsr #0x10
    strh r1, [r2, #0x8]
    ldr r2, [r7]
    ldrh r1, [r2, #0xa]
    and r1, r1, r6, lsr #0x10
    strh r1, [r2, #0xa]
    ldr r2, [r7]
    ldrh r1, [r2, #0xc]
    and r1, r1, r6, lsr #0x10
    strh r1, [r2, #0xc]
    bl OS_RestoreIrq
    mov r0, r5
    bl func_020a3840
    b .L_cc
.L_c4:
    mov r0, r5
    bl func_ov004_021fb3f0
.L_cc:
    add r0, r5, #0x1
    mov r0, r0, lsl #0x10
    mov r5, r0, lsr #0x10
    cmp r5, #0x10
    bcc .L_1c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02293c48
