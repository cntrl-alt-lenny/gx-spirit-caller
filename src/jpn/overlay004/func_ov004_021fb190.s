; func_ov004_021fb190 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022939e8
        .extern func_020a1b54
        .extern func_020a374c
        .global func_ov004_021fb190
        .arm
func_ov004_021fb190:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r1, #0x2
    mov r4, r0
    bl func_020a1b54
    cmp r0, #0x0
    bne .L_a4
    mov r0, #0x1
    mvn r0, r0, lsl r4
    mov r5, r0, lsl #0x10
    bl OS_DisableIrq
    ldr r1, _LIT0
    ldr r3, [r1]
    ldrh r2, [r3, #0x2]
    and r2, r2, r5, lsr #0x10
    strh r2, [r3, #0x2]
    ldr r3, [r1]
    ldrh r2, [r3, #0x4]
    and r2, r2, r5, lsr #0x10
    strh r2, [r3, #0x4]
    ldr r3, [r1]
    ldrh r2, [r3, #0x6]
    and r2, r2, r5, lsr #0x10
    strh r2, [r3, #0x6]
    ldr r3, [r1]
    ldrh r2, [r3, #0x8]
    and r2, r2, r5, lsr #0x10
    strh r2, [r3, #0x8]
    ldr r3, [r1]
    ldrh r2, [r3, #0xa]
    and r2, r2, r5, lsr #0x10
    strh r2, [r3, #0xa]
    ldr r2, [r1]
    ldrh r1, [r2, #0xc]
    and r1, r1, r5, lsr #0x10
    strh r1, [r2, #0xc]
    bl OS_RestoreIrq
    mov r0, r4
    bl func_020a374c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_a4:
    bl OS_DisableIrq
    ldr r1, _LIT0
    mov ip, #0x1
    ldr r5, [r1]
    mvn r2, ip, lsl r4
    ldrh r3, [r5, #0x6]
    and r2, r3, r2
    strh r2, [r5, #0x6]
    ldr r2, [r1]
    ldrh r1, [r2, #0x8]
    orr r1, r1, ip, lsl r4
    strh r1, [r2, #0x8]
    bl OS_RestoreIrq
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022939e8
