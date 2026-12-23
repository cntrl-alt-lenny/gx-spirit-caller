; func_ov004_021f2488 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209388
        .extern data_ov004_022093dc
        .extern data_ov004_02293968
        .extern data_ov004_02293970
        .extern data_ov004_02293974
        .extern func_ov004_021e3620
        .extern func_ov004_021e38ac
        .extern func_ov004_021e3c14
        .extern func_ov004_021e76bc
        .extern func_ov004_021e7744
        .extern func_ov004_021f0118
        .extern func_ov004_021f05fc
        .extern func_ov004_021f06e4
        .extern func_ov004_021f14c8
        .extern func_ov004_021f21bc
        .extern func_ov004_021f2218
        .extern func_ov004_021f2270
        .extern func_ov004_021f76f4
        .extern func_ov004_021f88a0
        .extern func_ov004_021fe590
        .extern func_ov004_021fef2c
        .extern func_ov004_021ff71c
        .extern func_ov004_02200900
        .global func_ov004_021f2488
        .arm
func_ov004_021f2488:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    bl func_ov004_021f88a0
    mov r5, r0
    mov r0, #0x48
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r1, _LIT0
    mov r2, #0xc
    str r0, [r1]
    ldrb r3, [r5, #0xf6]
    strb r3, [r0, #0x43]
    ldr r0, [r1]
    strb r2, [r0, #0x42]
    bl func_ov004_021f2218
    bl func_ov004_021f2270
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_70
    bl func_ov004_021e76bc
    ldr r1, _LIT2
    ldrb r2, [r5, #0xf4]
    ldrsb r1, [r1, r0]
    mov r0, #0x30
    add r2, r2, #0x1
    bl func_ov004_021e3620
    b .L_80
.L_70:
    mov r0, #0x45
    mvn r1, #0x0
    mov r2, #0x0
    bl func_ov004_021e3620
.L_80:
    mov r0, #0x1
    bl func_ov004_021e38ac
    bl func_ov004_021e3c14
    ldr r0, _LIT3
    mov r1, #0x37
    ldrh r3, [r0]
    ldr r2, _LIT4
    mov r0, #0x2
    mul r4, r3, r1
    smull r1, r3, r2, r4
    add r3, r4, r3
    mov r3, r3, asr #0x7
    mov r1, r4, lsr #0x1f
    add r3, r1, r3
    str r3, [sp]
    mov r1, #0x55
    mov r2, #0xf1
    mov r3, #0x41
    bl func_ov004_021f76f4
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021fef2c
    ldr r6, _LIT0
    mov r4, #0x0
    ldr r2, [r6]
    ldr r1, _LIT5
    str r0, [r2, #0x14]
    ldrb r8, [r1, #0x1]
    mov r7, r4
.L_f4:
    mov r0, r7
    mov r1, r8
    bl func_ov004_021fe590
    ldr r1, [r6]
    add r1, r1, r4, lsl #0x2
    add r4, r4, #0x1
    str r0, [r1, #0x18]
    cmp r4, #0x7
    blt .L_f4
    ldrb r0, [r5, #0xe7]
    cmp r0, #0x1
    beq .L_130
    cmp r0, #0x2
    beq .L_164
    b .L_194
.L_130:
    mov r0, #0x0
    mov r1, #0x50
    bl func_ov004_021fe590
    ldr r1, _LIT0
    ldr r2, [r1]
    str r0, [r2, #0x34]
    ldr r0, [r1]
    ldr r1, [r0, #0x34]
    ldrh r0, [r1, #0x4]
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
    b .L_194
.L_164:
    mov r0, #0x0
    mov r1, #0x51
    bl func_ov004_021fe590
    ldr r1, _LIT0
    ldr r2, [r1]
    str r0, [r2, #0x34]
    ldr r0, [r1]
    ldr r1, [r0, #0x34]
    ldrh r0, [r1, #0x4]
    bic r0, r0, #0xc00
    orr r0, r0, #0xc00
    strh r0, [r1, #0x4]
.L_194:
    ldr r1, _LIT6
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x6e
    bl func_ov004_02200900
    ldr r2, _LIT0
    ldr r1, _LIT7
    ldr r2, [r2]
    mov r3, #0x78
    str r0, [r2, #0x3c]
    mov r0, #0x0
    mov r2, r0
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1]
    bl func_ov004_021f14c8
    bl func_ov004_021f05fc
    ldr r0, _LIT8
    bl func_ov004_021e7744
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293974
_LIT1: .word data_ov004_02293968
_LIT2: .word data_ov004_02209388
_LIT3: .word data_ov004_02293970
_LIT4: .word 0xe1fc780f
_LIT5: .word data_ov004_022093dc
_LIT6: .word func_ov004_021f06e4
_LIT7: .word func_ov004_021f0118
_LIT8: .word func_ov004_021f21bc
