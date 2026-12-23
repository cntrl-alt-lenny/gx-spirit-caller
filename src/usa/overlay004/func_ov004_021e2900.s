; func_ov004_021e2900 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern data_ov004_02292358
        .extern data_ov004_0229235c
        .extern data_ov004_02292374
        .extern data_ov004_02292378
        .extern data_ov004_0229237c
        .extern data_ov004_02292388
        .extern data_ov004_02292390
        .extern data_ov004_022923b0
        .extern func_0207b8d8
        .extern func_0207bda8
        .extern func_0207bde0
        .extern func_0207c124
        .global func_ov004_021e2900
        .thumb
func_ov004_021e2900:
    push {lr}
    sub sp, #0x4
    cmp r0, #0x0
    bne .L_a
    b .L_3de
.L_a:
    mov r1, #0x0
    ldrsh r2, [r0, r1]
    cmp r2, #0x9
    bls .L_14
    b .L_3d0
.L_14:
    add r2, r2, r2
    add r2, pc
    ldrh r2, [r2, #0x8]
    lsl r2, r2, #0x10
    asr r2, r2, #0x10
    add r2, pc
    bx r2
.L_22:
    .short .L_3d0 - .L_22 + 1
    .short .L_36 - .L_22 + 1
    .short .L_328 - .L_22 + 1
    .short .L_e6 - .L_22 + 1
    .short .L_16e - .L_22 + 1
    .short .L_12a - .L_22 + 1
    .short .L_248 - .L_22 + 1
    .short .L_36c - .L_22 + 1
    .short .L_386 - .L_22 + 1
    .short .L_398 - .L_22 + 1
.L_36:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_cc
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x4
    bne .L_5e
    mov r2, #0x3
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_54
    b .L_3de
.L_54:
    mov r0, #0x6
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_5e:
    cmp r2, #0x6
    bne .L_94
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r1, [r1]
    ldr r2, _LIT4
    ldr r2, [r2]
    bl func_0207bda8
    cmp r0, #0x3
    bne .L_78
    b .L_3de
.L_78:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_88
    b .L_3de
.L_88:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_94:
    cmp r2, #0x8
    beq .L_9a
    b .L_3de
.L_9a:
    ldr r0, _LIT5
    ldr r0, [r0]
    ldr r1, _LIT6
    ldr r1, [r1]
    ldr r2, _LIT7
    ldr r2, [r2]
    bl func_0207b8d8
    cmp r0, #0x3
    bne .L_b0
    b .L_3de
.L_b0:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_c0
    b .L_3de
.L_c0:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_cc:
    mov r3, #0x1
    ldr r0, _LIT0
    str r3, [r0]
    ldr r0, _LIT1
    ldr r3, [r0]
    cmp r3, #0x0
    bne .L_dc
    b .L_3de
.L_dc:
    add r0, r2, #0x0
    blx r3
    add sp, #0x4
    pop {r3}
    bx r3
.L_e6:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_110
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x6
    beq .L_f8
    b .L_3de
.L_f8:
    mov r2, #0x5
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_106
    b .L_3de
.L_106:
    mov r0, #0x8
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_110:
    mov r2, #0x3
    ldr r0, _LIT0
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_120
    b .L_3de
.L_120:
    mov r0, #0x9
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_12a:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_154
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x8
    beq .L_13c
    b .L_3de
.L_13c:
    mov r2, #0x7
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_14a
    b .L_3de
.L_14a:
    mov r0, #0xc
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_154:
    mov r2, #0x3
    ldr r0, _LIT0
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_164
    b .L_3de
.L_164:
    mov r0, #0xd
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_16e:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_22e
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x4
    bne .L_196
    mov r2, #0x3
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_18c
    b .L_3de
.L_18c:
    mov r0, #0xa
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_196:
    cmp r2, #0x6
    bne .L_1cc
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r1, [r1]
    ldr r2, _LIT4
    ldr r2, [r2]
    bl func_0207bda8
    cmp r0, #0x3
    bne .L_1b0
    b .L_3de
.L_1b0:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_1c0
    b .L_3de
.L_1c0:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_1cc:
    cmp r2, #0x2
    bne .L_1f6
    bl func_0207bde0
    cmp r0, #0x3
    bne .L_1da
    b .L_3de
.L_1da:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_1ea
    b .L_3de
.L_1ea:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_1f6:
    cmp r2, #0x8
    beq .L_1fc
    b .L_3de
.L_1fc:
    ldr r0, _LIT5
    ldr r0, [r0]
    ldr r1, _LIT6
    ldr r1, [r1]
    ldr r2, _LIT7
    ldr r2, [r2]
    bl func_0207b8d8
    cmp r0, #0x3
    bne .L_212
    b .L_3de
.L_212:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_222
    b .L_3de
.L_222:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_22e:
    mov r2, #0x3
    ldr r0, _LIT0
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_23e
    b .L_3de
.L_23e:
    mov r0, #0xb
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_248:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_310
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x4
    bne .L_270
    mov r2, #0x3
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_266
    b .L_3de
.L_266:
    mov r0, #0xe
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_270:
    cmp r2, #0x6
    bne .L_2a6
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r1, [r1]
    ldr r2, _LIT4
    ldr r2, [r2]
    bl func_0207bda8
    cmp r0, #0x3
    bne .L_28a
    b .L_3de
.L_28a:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_29a
    b .L_3de
.L_29a:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_2a6:
    cmp r2, #0x2
    bne .L_2d0
    bl func_0207bde0
    cmp r0, #0x3
    bne .L_2b4
    b .L_3de
.L_2b4:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_2c4
    b .L_3de
.L_2c4:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_2d0:
    cmp r2, #0x8
    bne .L_302
    ldr r0, _LIT5
    ldr r0, [r0]
    ldr r1, _LIT6
    ldr r1, [r1]
    ldr r2, _LIT7
    ldr r2, [r2]
    bl func_0207b8d8
    cmp r0, #0x3
    beq .L_3de
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_3de
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_302:
    cmp r2, #0x7
    bne .L_3de
    mov r1, #0x3
    str r1, [r0]
    add sp, #0x4
    pop {r3}
    bx r3
.L_310:
    mov r2, #0x3
    ldr r0, _LIT0
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_3de
    mov r0, #0xf
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_328:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_354
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x2
    bne .L_3de
    bl func_0207c124
    mov r1, #0x0
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_3de
    mov r0, #0x14
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_354:
    mov r3, #0x3
    ldr r0, _LIT0
    str r3, [r0]
    ldr r0, _LIT1
    ldr r3, [r0]
    cmp r3, #0x0
    beq .L_3de
    add r0, r2, #0x0
    blx r3
    add sp, #0x4
    pop {r3}
    bx r3
.L_36c:
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x5
    bne .L_3de
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_3de
    mov r0, #0x5
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_386:
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_3de
    mov r0, #0x4
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_398:
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    b .L_3c0
_LIT0: .word data_ov004_0229235c
_LIT1: .word data_ov004_022923b0
_LIT2: .word data_ov004_02292374
_LIT3: .word data_ov004_02292378
_LIT4: .word data_ov004_02292390
_LIT5: .word data_ov004_0229237c
_LIT6: .word data_ov004_02292358
_LIT7: .word data_ov004_02292388
.L_3c0:
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_3de
    mov r0, #0x3
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_3d0:
    ldr r0, _LIT8
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_3de
    mov r0, #0x1
    mov r1, #0x0
    blx r2
.L_3de:
    add sp, #0x4
    pop {r3}
    bx r3
_LIT8: .word data_ov004_022923b0
