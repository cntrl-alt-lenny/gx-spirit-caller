; func_ov004_021faa84 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022939e8
        .extern func_02094688
        .global func_ov004_021faa84
        .arm
func_ov004_021faa84:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x14
    mov r4, r0
    bl OS_DisableIrq
    ldr r1, _LIT0
    mov r2, #0x1
    ldr r3, [r1]
    mov r1, r2, lsl r4
    mov r1, r1, lsl #0x10
    ldrh r2, [r3, #0x2]
    mov r4, r1, lsr #0x10
    mov r5, r0
    ands r1, r2, r4
    bne .L_48
    bl OS_RestoreIrq
    add sp, sp, #0x14
    mov r0, #0x0
    ldmia sp!, {r4, r5, pc}
.L_48:
    add r1, sp, #0x0
    mov r0, r3
    mov r2, #0xe
    bl func_02094688
    mov r0, r5
    bl OS_RestoreIrq
    ldrh r0, [sp, #0x4]
    ands r0, r0, r4
    addne sp, sp, #0x14
    movne r0, #0x2
    ldmneia sp!, {r4, r5, pc}
    ldrh r0, [sp, #0x6]
    ands r0, r0, r4
    addne sp, sp, #0x14
    movne r0, #0x3
    ldmneia sp!, {r4, r5, pc}
    ldrh r0, [sp, #0x8]
    ands r0, r0, r4
    addne sp, sp, #0x14
    movne r0, #0x4
    ldmneia sp!, {r4, r5, pc}
    ldrh r0, [sp, #0xa]
    ands r0, r0, r4
    addne sp, sp, #0x14
    movne r0, #0x5
    ldmneia sp!, {r4, r5, pc}
    ldrh r0, [sp, #0xc]
    ands r0, r0, r4
    movne r0, #0x6
    moveq r0, #0x1
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022939e8
