; func_ov004_021f42b4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022096f4
        .extern data_ov004_022096f8
        .extern data_ov004_02293bf0
        .extern data_ov004_02293bf4
        .extern func_ov004_021f7178
        .extern func_ov004_021f86a8
        .extern func_ov004_021fe330
        .global func_ov004_021f42b4
        .arm
func_ov004_021f42b4:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldrb r7, [r2]
    ldrb r6, [r2, #0x1]
    ldrb r5, [r2, #0x2]
    ldrb r4, [r2, #0x3]
    ldrb lr, [r1]
    ldrb ip, [r1, #0x1]
    ldrb r3, [r1, #0x2]
    ldrb r2, [r1, #0x3]
    ldr r0, _LIT2
    strb r7, [sp]
    ldrb r1, [r0]
    strb r2, [sp, #0x7]
    strb r6, [sp, #0x1]
    strb r5, [sp, #0x2]
    strb r4, [sp, #0x3]
    strb lr, [sp, #0x4]
    strb ip, [sp, #0x5]
    strb r3, [sp, #0x6]
    cmp r1, #0x3
    add r2, sp, #0x0
    addhi sp, sp, #0xc
    ldmhiia sp!, {r4, r5, r6, r7, pc}
    ldr r0, _LIT3
    ldrb r1, [r2, r1]
    ldr r0, [r0]
    ldr r0, [r0]
    mov r2, r1
    bl func_ov004_021f7178
    ldr r0, _LIT2
    ldrb r0, [r0]
    cmp r0, #0x3
    addeq sp, sp, #0xc
    ldmeqia sp!, {r4, r5, r6, r7, pc}
    bl func_ov004_021f86a8
    ldr r1, _LIT2
    ldr r2, _LIT3
    ldrb r3, [r1]
    ldr r2, [r2]
    cmp r0, #0x2
    movgt r0, #0x3
    add r1, sp, #0x4
    add r2, r2, r3, lsl #0x2
    ldrb r3, [r1, r0]
    ldr r0, [r2, #0x4]
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021fe330
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022096f4
_LIT1: .word data_ov004_022096f8
_LIT2: .word data_ov004_02293bf0
_LIT3: .word data_ov004_02293bf4
