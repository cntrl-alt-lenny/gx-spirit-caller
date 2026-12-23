; func_ov004_021fb358 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022939e8
        .extern func_020a1b54
        .extern func_020a374c
        .global func_ov004_021fb358
        .arm
func_ov004_021fb358:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r1, #0x1
    mov r4, r0
    bl func_020a1b54
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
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
_LIT0: .word data_ov004_022939e8
