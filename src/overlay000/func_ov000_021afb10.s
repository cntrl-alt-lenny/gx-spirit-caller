; func_ov000_021afb10 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c758c
        .extern data_ov000_021c7594
        .extern func_0201d620
        .extern func_ov000_021aaee4
        .extern func_ov000_021ab01c
        .global func_ov000_021afb10
        .arm
func_ov000_021afb10:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, fp, lr}
    sub sp, sp, #0x20
    ldr r0, _LIT0
    ldr r0, [r0, #0xc]
    cmp r0, #0x0
    addeq sp, sp, #0x20
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, fp, pc}
    ldr r0, _LIT1
    ldr r2, _LIT1
    ldr r0, [r0, #0x4]
    ldr r1, _LIT2
    ldr r4, [r2, #0x8]
    bl func_0201d620
    ldr r1, _LIT1
    ldr r8, _LIT3
    ldr r7, [r1, #0x18]
    ldr r9, _LIT4
    add r5, r0, #0xc
    mov r6, #0x0
    add fp, sp, #0xc
.L_50:
    ldrh r0, [r4]
    add r3, sp, #0x10
    and r1, r0, #0x1f
    str r1, [sp, #0x1c]
    mov r1, r0, asr #0x5
    mov r0, r0, asr #0xa
    and r1, r1, #0x1f
    and r0, r0, #0x1f
    str r0, [sp, #0x14]
    str r1, [sp, #0x18]
    str fp, [sp]
    add r0, sp, #0x8
    str r0, [sp, #0x4]
    ldr r1, [sp, #0x1c]
    ldr r0, [sp, #0x18]
    rsb r1, sl, r1, lsl #0x14
    rsb r2, sl, r0, lsl #0x14
    smull ip, r0, r9, r1
    add r0, r1, r0
    mov r1, r1, lsr #0x1f
    add r0, r1, r0, asr #0x4
    smull ip, r1, r9, r2
    add r1, r2, r1
    mov r2, r2, lsr #0x1f
    add r1, r2, r1, asr #0x4
    ldr r2, [sp, #0x14]
    rsb ip, sl, r2, lsl #0x14
    smull lr, r2, r9, ip
    add r2, ip, r2
    mov ip, ip, lsr #0x1f
    add r2, ip, r2, asr #0x4
    bl func_ov000_021aaee4
    ldr r0, [sp, #0x10]
    ldr r1, [sp, #0xc]
    add r0, r0, r7
    str r0, [sp, #0x10]
    cmp r0, #0x168000
    subgt r0, r0, #0x168000
    strgt r0, [sp, #0x10]
    str r1, [sp]
    ldr r2, [sp, #0x8]
    add r0, sp, #0x1c
    str r2, [sp, #0x4]
    ldr r3, [sp, #0x10]
    add r1, sp, #0x18
    add r2, sp, #0x14
    bl func_ov000_021ab01c
    ldr r1, [sp, #0x1c]
    ldr r0, [sp, #0x14]
    rsb r2, r1, r1, lsl #0x5
    rsb r1, r0, r0, lsl #0x5
    smull r0, r3, r8, r2
    add r6, r6, #0x1
    add r3, r2, r3
    mov r0, r2, lsr #0x1f
    add r3, r0, r3, asr #0x7
    mov r0, r3, asr #0xc
    and r3, r0, #0x1f
    smull r0, r2, r8, r1
    add r2, r1, r2
    mov r0, r1, lsr #0x1f
    ldr r1, [sp, #0x18]
    add r2, r0, r2, asr #0x7
    mov r0, r2, asr #0xc
    rsb r1, r1, r1, lsl #0x5
    smull ip, r2, r8, r1
    add r2, r1, r2
    mov r1, r1, lsr #0x1f
    add r2, r1, r2, asr #0x7
    mov r0, r0, lsl #0x1b
    mov r1, r2, asr #0xc
    mov r0, r0, lsr #0x11
    mov r1, r1, lsl #0x1b
    mov r0, r0, lsl #0x10
    mov r1, r1, lsr #0x16
    orr r0, r1, r0, lsr #0x10
    orr r0, r3, r0
    add r4, r4, #0x2
    strh r0, [r5], #0x2
    cmp r6, #0x100
    blt .L_50
    ldr r0, _LIT1
    add r7, r7, #0x5000
    ldr r0, [r0, #0x2c]
    cmp r7, #0x168000
    orr r1, r0, #0x200000
    ldr r0, _LIT1
    subgt r7, r7, #0x168000
    str r1, [r0, #0x2c]
    ldr r0, _LIT1
    str r7, [r0, #0x18]
    add sp, sp, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, r9, fp, pc}
_LIT0: .word data_ov000_021c758c
_LIT1: .word data_ov000_021c7594
_LIT2: .word 0x50414c54
_LIT3: .word 0x80808081
_LIT4: .word 0x84210843
