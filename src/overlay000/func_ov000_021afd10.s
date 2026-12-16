; func_ov000_021afd10 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_020bef80
        .extern data_ov000_021c758c
        .extern data_ov000_021c7594
        .extern func_0201d4b4
        .extern func_ov000_021ab4ec
        .extern func_ov000_021ab520
        .extern func_ov000_021ab564
        .extern func_ov000_021ab5ac
        .extern func_ov000_021af720
        .extern func_ov000_021afadc
        .extern func_ov000_021afb10
        .extern func_ov000_021afce8
        .extern func_ov000_021b0b04
        .global func_ov000_021afd10
        .arm
func_ov000_021afd10:
    stmdb sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x18
    ldr r0, _LIT0
    ldr r1, [r0, #0x28]
    ldr r0, [r0, #0x34]
    mov r3, r1, lsl #0x1c
    mov r2, r1, lsl #0x14
    mov r1, r0, lsl #0x18
    mov r0, r3, lsr #0x1c
    str r0, [sp, #0x14]
    mov r0, r2, lsr #0x18
    str r0, [sp, #0x10]
    movs r0, r1, lsr #0x18
    beq .L_550
    ldr r0, _LIT1
    ldr r0, [r0, #0x2c]
    mov r0, r0, lsl #0x18
    mov r0, r0, lsr #0x18
    subs r0, r0, #0x4
    str r0, [sp, #0xc]
    movmi r0, #0x0
    strmi r0, [sp, #0xc]
    ldr r0, _LIT1
    ldr r0, [r0, #0x2c]
    mov r0, r0, lsl #0x13
    movs r0, r0, lsr #0x1f
    beq .L_8c
    cmp r0, #0x1
    bne .L_8c
    ldr r0, [sp, #0xc]
    cmp r0, #0x0
    bne .L_8c
    mov r0, #0x1
    mov r1, #0x4
    bl func_ov000_021ab4ec
.L_8c:
    ldr r0, [sp, #0xc]
    ldr r1, _LIT2
    mov r2, r0, lsl #0xe
    smull r0, r3, r1, r2
    ldr r0, _LIT1
    ldr r1, [r0, #0x2c]
    ldr r0, [sp, #0xc]
    add r3, r3, r0, lsl #0xe
    mov r0, r2, lsr #0x1f
    add r3, r0, r3, asr #0x7
    mov r0, r3, asr #0x4
    mov r0, r0, lsl #0x1
    add r2, r0, #0x1
    mov r0, r1, lsl #0x13
    ldr r1, _LIT3
    mov r2, r2, lsl #0x1
    ldrsh r1, [r1, r2]
    movs r0, r0, lsr #0x1f
    rsb r0, r1, r1, lsl #0x8
    mov r4, r0, asr #0xc
    mov r0, #0x7
    rsbne r4, r4, #0xff
    bl func_0201d4b4
    ldr r1, _LIT1
    ldr r1, [r1, #0x2c]
    mov r2, r1, lsl #0x14
    mov r2, r2, lsr #0x1c
    cmp r2, #0x4
    addls pc, pc, r2, lsl #0x2
    b .L_530
    b .L_118
    b .L_198
    b .L_288
    b .L_36c
    b .L_450
.L_118:
    mov r1, #0x28
    mul r5, r4, r1
    ldr r4, _LIT2
    mov r7, #0x0
    smull r3, r1, r4, r5
    mov r2, r5, lsr #0x1f
    add r1, r5, r1
    add r1, r2, r1, asr #0x7
    mov r4, r7
    mov r5, r7
    mov r3, #0x8
    mov r6, r7
.L_148:
    mov r8, r6
.L_14c:
    sub r9, r1, r8
    cmp r9, #0x0
    movgt r2, r9
    movle r2, r5
    cmp r2, #0x8
    bge .L_170
    cmp r9, #0x0
    movle r9, r4
    b .L_174
.L_170:
    mov r9, r3
.L_174:
    orr r2, r9, #0x6000
    add r8, r8, #0x1
    strh r2, [r0], #0x2
    cmp r8, #0x20
    blt .L_14c
    add r7, r7, #0x1
    cmp r7, #0x18
    blt .L_148
    b .L_530
.L_198:
    mov r1, #0x14
    mul r5, r4, r1
    ldr r3, _LIT2
    mov fp, #0x0
    smull r2, r1, r3, r5
    add r1, r5, r1
    mov r2, r5, lsr #0x1f
    add r1, r2, r1, asr #0x7
    str fp, [sp]
    str r1, [sp, #0x8]
.L_1c0:
    ldr r1, [sp, #0x8]
    mov r5, #0x0
    sub r4, r1, fp
    ldr r1, [sp]
    rsb r2, fp, #0x17
    mov r2, r2, lsl #0x5
    add ip, r0, r1, lsl #0x1
    mov r1, #0x8
    add r6, r0, r2, lsl #0x1
    mov r9, r5
    mov r2, r5
    mov r3, r5
    mov sl, r5
    mov lr, r1
.L_1f8:
    cmp r4, #0x0
    movgt r7, r4
    movle r7, r3
    cmp r7, #0x8
    bge .L_21c
    cmp r4, #0x0
    movgt r7, r4
    movle r7, r2
    b .L_220
.L_21c:
    mov r7, r1
.L_220:
    orr r8, r7, #0x6800
    mov r7, r5, lsl #0x1
    cmp r4, #0x0
    strh r8, [r7, ip]
    movgt r7, r4
    movle r7, sl
    cmp r7, #0x8
    bge .L_250
    cmp r4, #0x0
    movgt r7, r4
    movle r7, r9
    b .L_254
.L_250:
    mov r7, lr
.L_254:
    orr r8, r7, #0x6000
    mov r7, r5, lsl #0x1
    strh r8, [r7, r6]
    add r5, r5, #0x1
    cmp r5, #0x20
    blt .L_1f8
    ldr r1, [sp]
    add fp, fp, #0x1
    add r1, r1, #0x20
    cmp fp, #0xc
    str r1, [sp]
    blt .L_1c0
    b .L_530
.L_288:
    mov r1, #0x14
    mul r5, r4, r1
    ldr r4, _LIT2
    mov r2, r5, lsr #0x1f
    smull r3, r1, r4, r5
    add r1, r5, r1
    add r1, r2, r1, asr #0x7
    str r1, [sp, #0x4]
    mov fp, #0x0
.L_2ac:
    ldr r1, [sp, #0x4]
    add r2, fp, #0xc
    rsb r3, fp, #0xb
    mov r5, #0x0
    sub r4, r1, fp
    mov r1, r2, lsl #0x5
    mov r3, r3, lsl #0x5
    add r6, r0, r1, lsl #0x1
    mov r1, #0x8
    add ip, r0, r3, lsl #0x1
    mov r9, r5
    mov r2, r5
    mov r3, r5
    mov sl, r5
    mov lr, r1
.L_2e8:
    cmp r4, #0x0
    movgt r7, r4
    movle r7, r3
    cmp r7, #0x8
    bge .L_30c
    cmp r4, #0x0
    movgt r7, r4
    movle r7, r2
    b .L_310
.L_30c:
    mov r7, r1
.L_310:
    orr r8, r7, #0x6000
    mov r7, r5, lsl #0x1
    cmp r4, #0x0
    strh r8, [r7, ip]
    movgt r7, r4
    movle r7, sl
    cmp r7, #0x8
    bge .L_340
    cmp r4, #0x0
    movgt r7, r4
    movle r7, r9
    b .L_344
.L_340:
    mov r7, lr
.L_344:
    orr r8, r7, #0x6000
    mov r7, r5, lsl #0x1
    strh r8, [r7, r6]
    add r5, r5, #0x1
    cmp r5, #0x20
    blt .L_2e8
    add fp, fp, #0x1
    cmp fp, #0xc
    blt .L_2ac
    b .L_530
.L_36c:
    mov r1, r1, lsl #0x13
    cmp r4, #0x80
    mov r3, r1, lsr #0x1f
    bge .L_394
    cmp r3, #0x0
    movgt r2, #0x1
    movle r2, #0x0
    add r1, r4, r4, lsr #0x1f
    rsb r5, r2, #0x1
    b .L_3ac
.L_394:
    cmp r3, #0x0
    movgt r2, #0x1
    movle r2, #0x0
    sub r1, r4, #0x80
    add r1, r1, r1, lsr #0x1f
    rsb r5, r2, #0x2
.L_3ac:
    mov r2, r1, asr #0x1
    orr r1, r5, #0x6000
    mov r4, #0x0
    mov r1, r1, lsl #0x10
    mov sl, #0x1
    mov r7, r1, lsr #0x10
    mov fp, r4
    mov r9, sl
    mov r1, r4
.L_3d0:
    rsb r6, r4, #0x17
    mov r6, r6, lsl #0x5
    add lr, r6, #0x1f
    mov r5, #0x0
    add r6, r0, fp, lsl #0x1
.L_3e4:
    sub r8, r2, r5
    cmp r3, #0x0
    mov ip, r1
    sub r8, r8, r4
    ble .L_404
    cmp r8, #0x0
    movle ip, r9
    b .L_414
.L_404:
    cmp r8, #0x0
    movle r8, r1
    cmp r8, #0x0
    movgt ip, sl
.L_414:
    cmp ip, #0x0
    beq .L_430
    mov r8, r5, lsl #0x1
    strh r7, [r8, r6]
    sub r8, lr, r5
    mov r8, r8, lsl #0x1
    strh r7, [r0, r8]
.L_430:
    add r5, r5, #0x1
    cmp r5, #0x20
    blt .L_3e4
    add fp, fp, #0x20
    add r4, r4, #0x1
    cmp r4, #0x18
    blt .L_3d0
    b .L_530
.L_450:
    mov r1, r1, lsl #0x13
    cmp r4, #0x80
    mov r3, r1, lsr #0x1f
    bge .L_478
    cmp r3, #0x0
    movgt r2, #0x1
    movle r2, #0x0
    add r1, r4, r4, lsr #0x1f
    rsb r4, r2, #0x1
    b .L_490
.L_478:
    cmp r3, #0x0
    movgt r2, #0x1
    sub r1, r4, #0x80
    movle r2, #0x0
    add r1, r1, r1, lsr #0x1f
    rsb r4, r2, #0x2
.L_490:
    mov r2, r1, asr #0x1
    orr r1, r4, #0x6000
    mov r6, #0x0
    mov r1, r1, lsl #0x10
    mov lr, #0x1
    mov r9, r1, lsr #0x10
    mov fp, r6
    mov ip, lr
    mov r1, r6
.L_4b4:
    rsb r4, r6, #0x17
    mov r4, r4, lsl #0x5
    mov r7, #0x0
    add r5, r4, #0x1f
    add r8, r0, fp, lsl #0x1
.L_4c8:
    sub sl, r2, r7
    cmp r3, #0x0
    mov r4, r1
    sub sl, sl, r6
    ble .L_4e8
    cmp sl, #0x0
    movle r4, ip
    b .L_4f8
.L_4e8:
    cmp sl, #0x0
    movle sl, r1
    cmp sl, #0x0
    movgt r4, lr
.L_4f8:
    cmp r4, #0x0
    beq .L_514
    mov r4, r7, lsl #0x1
    strh r9, [r4, r8]
    sub r4, r5, r7
    mov r4, r4, lsl #0x1
    strh r9, [r0, r4]
.L_514:
    add r7, r7, #0x1
    cmp r7, #0x20
    blt .L_4c8
    add fp, fp, #0x20
    add r6, r6, #0x1
    cmp r6, #0xc
    blt .L_4b4
.L_530:
    ldr r0, _LIT1
    ldr r1, [r0, #0x2c]
    ldr r0, [sp, #0xc]
    bic r1, r1, #0xff
    and r0, r0, #0xff
    orr r1, r1, r0
    ldr r0, _LIT1
    str r1, [r0, #0x2c]
.L_550:
    ldr r0, _LIT1
    ldr r0, [r0, #0x20]
    mov r1, r0, lsl #0x1c
    mov r1, r1, lsr #0x1c
    cmp r1, #0x1
    beq .L_574
    cmp r1, #0x2
    beq .L_69c
    b .L_7d4
.L_574:
    mov r0, r0, lsl #0x14
    mov r0, r0, lsr #0x18
    add r4, r0, #0x4
    cmp r4, #0xff
    movgt r4, #0xff
    cmp r4, #0x20
    bge .L_5f8
    mov r1, r4, lsl #0xe
    mov r0, r1, asr #0x4
    add r0, r1, r0, lsr #0x1b
    mov r1, r0, asr #0x9
    ldr r0, _LIT3
    mov r1, r1, lsl #0x2
    ldrsh r5, [r0, r1]
    ldr r1, _LIT4
    ldr r2, _LIT5
    mov r0, r5, lsl #0x5
    rsb r0, r0, #0x0
    and r3, r1, r0, asr #0xc
    str r3, [r2]
    mov r0, #0x1
    mov r1, #0x1f
    str r3, [r2, #0x4]
    bl func_ov000_021ab564
    mov r0, #0x1
    mov r1, #0x23
    bl func_ov000_021ab520
    mov r0, r5, lsl #0x4
    mov r0, r0, asr #0xc
    rsb r1, r0, #0x0
    mov r0, #0x1
    bl func_ov000_021ab5ac
    b .L_67c
.L_5f8:
    bne .L_610
    bl func_ov000_021b0b04
    mov r0, #0x1
    sub r1, r0, #0x11
    bl func_ov000_021ab5ac
    b .L_67c
.L_610:
    cmp r4, #0x40
    bgt .L_670
    sub r0, r4, #0x20
    mov r1, r0, lsl #0xe
    mov r0, r1, asr #0x4
    add r0, r1, r0, lsr #0x1b
    mov r0, r0, asr #0x5
    rsb r0, r0, #0x4000
    mov r1, r0, asr #0x4
    ldr r0, _LIT3
    mov r1, r1, lsl #0x2
    ldrsh r1, [r0, r1]
    ldr r0, _LIT4
    ldr r2, _LIT5
    mov r3, r1, lsl #0x5
    mov r1, r1, lsl #0x4
    and r3, r0, r3, asr #0xc
    mov r0, r1, asr #0xc
    str r3, [r2]
    rsb r1, r0, #0x0
    mov r0, #0x1
    str r3, [r2, #0x4]
    bl func_ov000_021ab5ac
    b .L_67c
.L_670:
    bl func_ov000_021afce8
    mov r0, #0x0
    str r0, [sp, #0x14]
.L_67c:
    ldr r0, _LIT1
    ldr r1, [r0, #0x20]
    mov r0, r4, lsl #0x18
    bic r1, r1, #0xff0
    orr r1, r1, r0, lsr #0x14
    ldr r0, _LIT1
    str r1, [r0, #0x20]
    b .L_7d4
.L_69c:
    ldr r0, [sp, #0x10]
    add r0, r0, #0x1
    str r0, [sp, #0x10]
    cmp r0, #0xff
    movgt r0, #0xff
    strgt r0, [sp, #0x10]
    ldr r0, [sp, #0x10]
    cmp r0, #0x1
    bne .L_6d0
    bl func_ov000_021af720
    ldr r0, _LIT1
    mov r1, #0x0
    str r1, [r0, #0x18]
.L_6d0:
    ldr r0, [sp, #0x10]
    cmp r0, #0x20
    bne .L_728
    ldr r0, _LIT1
    ldr r0, [r0, #0x24]
    mov r1, r0, lsl #0x2
    mov r1, r1, lsr #0x1c
    cmp r1, #0x1
    beq .L_700
    cmp r1, #0x2
    beq .L_714
    b .L_724
.L_700:
    bic r0, r0, #0x1f
    orr r1, r0, #0x4
    ldr r0, _LIT1
    str r1, [r0, #0x24]
    b .L_724
.L_714:
    bic r0, r0, #0x1f
    orr r1, r0, #0x5
    ldr r0, _LIT1
    str r1, [r0, #0x24]
.L_724:
    bl func_ov000_021b0b04
.L_728:
    ldr r0, [sp, #0x10]
    cmp r0, #0x20
    bgt .L_774
    mov r0, #0x1
    mov r1, #0x3f
    bl func_ov000_021ab564
    mov r0, #0x1
    mov r1, #0x23
    bl func_ov000_021ab520
    ldr r0, [sp, #0x10]
    mov r1, r0, lsl #0xc
    mov r0, r1, asr #0x4
    add r0, r1, r0, lsr #0x1b
    mov r0, r0, asr #0x5
    mov r0, r0, lsl #0x4
    mov r1, r0, asr #0xc
    mov r0, #0x1
    bl func_ov000_021ab5ac
    b .L_7d4
.L_774:
    cmp r0, #0x60
    movgt r0, #0x0
    strgt r0, [sp, #0x14]
    bgt .L_7d4
    mov r0, #0x1
    mov r1, #0x3f
    bl func_ov000_021ab564
    mov r0, #0x1
    mov r1, #0x23
    bl func_ov000_021ab520
    ldr r0, [sp, #0x10]
    sub r0, r0, #0x20
    mov r1, r0, lsl #0xe
    mov r0, r1, asr #0x5
    add r0, r1, r0, lsr #0x1a
    mov r1, r0, asr #0xa
    ldr r0, _LIT3
    mov r1, r1, lsl #0x2
    ldrsh r1, [r0, r1]
    mov r0, #0x1
    rsb r1, r1, #0x1000
    mov r1, r1, lsl #0x4
    mov r1, r1, asr #0xc
    bl func_ov000_021ab5ac
.L_7d4:
    ldr r0, _LIT1
    ldr r0, [r0, #0x24]
    mov r0, r0, lsl #0x2
    mov r0, r0, lsr #0x1c
    cmp r0, #0x6
    addls pc, pc, r0, lsl #0x2
    b .L_8b8
    b .L_8b8
    b .L_880
    b .L_86c
    b .L_8b4
    b .L_8b8
    b .L_80c
    b .L_824
.L_80c:
    mov r1, #0x0
    sub r2, r1, #0xc000
    mov r0, #0x1
    mov r3, #0x10000
    bl func_ov000_021afadc
    b .L_8b8
.L_824:
    ldr r0, _LIT1
    ldr r4, _LIT1
    ldr r1, [r0, #0x1c]
    ldr r0, _LIT6
    mov r2, r1, lsr #0x4
    ldr r1, _LIT5
    and r0, r0, r2, lsl #0x10
    str r0, [r1]
    ldr r0, _LIT1
    mov r1, #0x0
    ldr r0, [r0, #0x1c]
    mov r2, r1
    add r5, r0, #0x1
    sub r3, r1, #0x1e000
    mov r0, #0x1
    str r5, [r4, #0x1c]
    bl func_ov000_021afadc
    b .L_8b8
.L_86c:
    mov r0, #0x0
    mov r2, #0x12000
    mov r1, r0
    sub r3, r2, #0x5a000
    bl func_ov000_021afadc
.L_880:
    ldr r0, _LIT1
    ldr r1, [r0, #0x1c]
    ldr r0, _LIT4
    rsb r2, r1, #0x0
    ldr r1, _LIT7
    and r0, r0, r2, lsr #0x3
    str r0, [r1]
    ldr r0, _LIT1
    ldr r0, [r0, #0x1c]
    add r1, r0, #0x1
    ldr r0, _LIT1
    str r1, [r0, #0x1c]
    b .L_8b8
.L_8b4:
    bl func_ov000_021afb10
.L_8b8:
    ldr r0, _LIT1
    ldr r1, [r0, #0x20]
    ldr r0, [sp, #0x14]
    bic r1, r1, #0xf
    and r0, r0, #0xff
    and r0, r0, #0xf
    orr r3, r1, r0
    ldr r0, _LIT1
    mov r1, r3, lsl #0x1c
    str r3, [r0, #0x20]
    movs r0, r1, lsr #0x1c
    addne sp, sp, #0x18
    ldmneia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
    ldr r0, _LIT1
    ldr r2, [r0, #0x24]
    mov r0, r2, lsl #0xb
    movs r1, r0, lsr #0x18
    addeq sp, sp, #0x18
    ldmeqia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
    mov r0, r3, lsl #0x4
    cmp r1, r0, lsr #0x18
    bne .L_938
    mov r0, r2, lsl #0x13
    mov r1, r0, lsr #0x18
    mov r0, r3, lsl #0xc
    cmp r1, r0, lsr #0x18
    bne .L_938
    mov r0, r2, lsl #0x6
    mov r1, r0, lsr #0x1b
    mov r0, r2, lsl #0x1b
    cmp r1, r0, lsr #0x1b
    beq .L_998
.L_938:
    ldr r0, _LIT1
    ldr r4, [r0, #0x24]
    ldr r3, [r0, #0x20]
    mov r0, r4, lsl #0x13
    mov r2, r0, lsr #0x18
    mov r0, r4, lsl #0xb
    mov r1, r0, lsr #0x18
    bic r3, r3, #0xff000
    mov r0, r2, lsl #0x18
    orr r3, r3, r0, lsr #0xc
    mov r0, r4, lsl #0x6
    mov r2, r0, lsr #0x1b
    bic r3, r3, #0xff00000
    mov r0, r1, lsl #0x18
    orr r0, r3, r0, lsr #0x4
    bic r0, r0, #0xff0
    bic r0, r0, #0xf
    orr r1, r0, #0x1
    bic r3, r4, #0x1f
    and r0, r2, #0x1f
    orr r2, r3, r0
    ldr r0, _LIT1
    str r2, [r0, #0x24]
    str r1, [r0, #0x20]
.L_998:
    ldr r0, _LIT1
    ldr r1, _LIT8
    ldr r2, [r0, #0x24]
    ldr r0, _LIT9
    and r0, r2, r0
    and r0, r0, r1
    bic r1, r0, #0x3e00000
    ldr r0, _LIT1
    str r1, [r0, #0x24]
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov000_021c758c
_LIT1: .word data_ov000_021c7594
_LIT2: .word 0x80808081
_LIT3: .word data_020bef80
_LIT4: .word 0x000001ff
_LIT5: .word 0x04001010
_LIT6: .word 0x01ff0000
_LIT7: .word 0x04001014
_LIT8: .word 0xffe01fff
_LIT9: .word 0xffffe01f
