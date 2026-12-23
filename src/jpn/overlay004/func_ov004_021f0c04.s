; func_ov004_021f0c04 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293970
        .extern data_ov004_02293974
        .extern func_0208bca0
        .extern func_0208bcf8
        .global func_ov004_021f0c04
        .arm
func_ov004_021f0c04:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    sub sp, sp, #0x8
    ldr r0, _LIT0
    mov r1, #0x1d
    ldrh r0, [r0]
    bl func_0208bcf8
    ldr r1, _LIT0
    mov r4, r0
    ldrh r0, [r1]
    mov r1, #0x1d
    bl func_0208bca0
    ldr r1, _LIT1
    rsb ip, r0, #0x34
    ldr r1, [r1]
    ldr r0, [r1, #0x34]
    cmp r0, #0x0
    beq .L_84
    cmp r4, #0x0
    moveq r0, #0x26
    streq r0, [sp]
    movne r0, #0x100
    strne r0, [sp]
    ldr r5, [r1, #0x34]
    ldr r1, _LIT2
    ldr r2, [r5]
    ldr r3, [sp]
    ldr r0, _LIT3
    and r2, r2, r1
    and r1, ip, #0xff
    and r3, r3, r0
    orr r0, r2, r1
    orr r0, r0, r3, lsl #0x10
    str r0, [r5]
.L_84:
    mov r3, ip
    mov r2, #0x0
    ldr r7, _LIT1
    ldr lr, _LIT4
    ldr r5, _LIT3
    ldr r6, _LIT2
.L_9c:
    ldr r0, [r7]
    and r8, r3, #0xff
    add r1, r0, r2, lsl #0x2
    ldr r0, [r1, #0x18]
    add r2, r2, #0x1
    ldr r9, [r0]
    cmp r2, #0x5
    and sl, r9, lr
    mov r9, sl, lsr #0x10
    str r9, [sp]
    ldr r9, [r0]
    and r0, r5, sl, lsr #0x10
    and r9, r9, #0xff
    str r9, [sp, #0x4]
    ldr r1, [r1, #0x18]
    add r3, r3, #0x1d
    ldr r9, [r1]
    and r9, r9, r6
    orr r8, r9, r8
    orr r0, r8, r0, lsl #0x10
    str r0, [r1]
    blt .L_9c
    cmp r4, #0x2
    bgt .L_15c
    ldr r6, [r7]
    ldr r0, _LIT4
    ldr r5, [r6, #0x2c]
    rsb r2, r4, #0x2
    ldr r3, [r5]
    mov r1, #0x1d
    and r0, r3, r0
    mov r3, r0, lsr #0x10
    str r3, [sp]
    ldr r5, [r5]
    mla r3, r2, r1, ip
    and r1, r5, #0xff
    str r1, [sp, #0x4]
    ldr r6, [r6, #0x2c]
    ldr r1, _LIT3
    ldr r5, [r6]
    ldr r2, _LIT2
    and r3, r3, #0xff
    and r2, r5, r2
    and r1, r1, r0, lsr #0x10
    orr r0, r2, r3
    orr r0, r0, r1, lsl #0x10
    str r0, [r6]
    b .L_178
.L_15c:
    ldr r1, [r7]
    ldr r0, _LIT2
    ldr r2, [r1, #0x2c]
    ldr r1, [r2]
    and r0, r1, r0
    orr r0, r0, #0x1000000
    str r0, [r2]
.L_178:
    cmp r4, #0x2
    blt .L_1ec
    cmp r4, #0x6
    bgt .L_1ec
    ldr r0, _LIT1
    ldr r1, _LIT4
    ldr r0, [r0]
    rsb r3, r4, #0x6
    ldr r6, [r0, #0x30]
    mov r2, #0x1d
    ldr r4, [r6]
    mla r2, r3, r2, ip
    and r5, r4, r1
    mov r1, r5, lsr #0x10
    str r1, [sp]
    ldr r3, [r6]
    ldr r1, _LIT2
    and r3, r3, #0xff
    str r3, [sp, #0x4]
    ldr r4, [r0, #0x30]
    ldr r0, _LIT3
    ldr r3, [r4]
    and r2, r2, #0xff
    and r1, r3, r1
    and r3, r0, r5, lsr #0x10
    orr r0, r1, r2
    orr r0, r0, r3, lsl #0x10
    str r0, [r4]
    b .L_20c
.L_1ec:
    ldr r1, _LIT1
    ldr r0, _LIT2
    ldr r1, [r1]
    ldr r2, [r1, #0x30]
    ldr r1, [r2]
    and r0, r1, r0
    orr r0, r0, #0x1000000
    str r0, [r2]
.L_20c:
    ldr r0, _LIT1
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x44]
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293970
_LIT1: .word data_ov004_02293974
_LIT2: .word 0xfe00ff00
_LIT3: .word 0x000001ff
_LIT4: .word 0x01ff0000
