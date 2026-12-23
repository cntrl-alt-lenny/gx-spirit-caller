; func_ov004_021ded68 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02292544
        .extern data_ov004_0229254c
        .extern data_ov004_02292550
        .extern data_ov004_02292554
        .extern data_ov004_02292558
        .extern data_ov004_0229255c
        .extern data_ov004_02292560
        .extern data_ov004_02292564
        .extern func_0207b9c0
        .extern func_0207be90
        .extern func_0207bec8
        .extern func_0207c20c
        .global func_ov004_021ded68
        .thumb
func_ov004_021ded68:
    push {lr}
    sub sp, #0x4
    cmp r0, #0x0
    bne .L_a
    b .L_384
.L_a:
    mov r1, #0x0
    ldrsh r2, [r0, r1]
    cmp r2, #0x7
    bls .L_14
    b .L_376
.L_14:
    add r2, r2, r2
    add r2, pc
    ldrh r2, [r2, #0x8]
    lsl r2, r2, #0x10
    asr r2, r2, #0x10
    add r2, pc
    bx r2
.L_22:
    .short .L_376 - .L_22 + 1
    .short .L_32 - .L_22 + 1
    .short .L_318 - .L_22 + 1
    .short .L_e2 - .L_22 + 1
    .short .L_16a - .L_22 + 1
    .short .L_126 - .L_22 + 1
    .short .L_244 - .L_22 + 1
    .short .L_35c - .L_22 + 1
.L_32:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_c8
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x4
    bne .L_5a
    mov r2, #0x3
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_50
    b .L_384
.L_50:
    mov r0, #0x6
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_5a:
    cmp r2, #0x6
    bne .L_90
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r1, [r1]
    ldr r2, _LIT4
    ldr r2, [r2]
    bl func_0207be90
    cmp r0, #0x3
    bne .L_74
    b .L_384
.L_74:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_84
    b .L_384
.L_84:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_90:
    cmp r2, #0x8
    beq .L_96
    b .L_384
.L_96:
    ldr r0, _LIT5
    ldr r0, [r0]
    ldr r1, _LIT6
    ldr r1, [r1]
    ldr r2, _LIT7
    ldr r2, [r2]
    bl func_0207b9c0
    cmp r0, #0x3
    bne .L_ac
    b .L_384
.L_ac:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_bc
    b .L_384
.L_bc:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_c8:
    mov r3, #0x1
    ldr r0, _LIT0
    str r3, [r0]
    ldr r0, _LIT1
    ldr r3, [r0]
    cmp r3, #0x0
    bne .L_d8
    b .L_384
.L_d8:
    add r0, r2, #0x0
    blx r3
    add sp, #0x4
    pop {r3}
    bx r3
.L_e2:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_10c
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x6
    beq .L_f4
    b .L_384
.L_f4:
    mov r2, #0x5
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_102
    b .L_384
.L_102:
    mov r0, #0x8
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_10c:
    mov r2, #0x3
    ldr r0, _LIT0
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_11c
    b .L_384
.L_11c:
    mov r0, #0x9
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_126:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_150
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x8
    beq .L_138
    b .L_384
.L_138:
    mov r2, #0x7
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_146
    b .L_384
.L_146:
    mov r0, #0xc
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_150:
    mov r2, #0x3
    ldr r0, _LIT0
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_160
    b .L_384
.L_160:
    mov r0, #0xd
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_16a:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_22a
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x4
    bne .L_192
    mov r2, #0x3
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_188
    b .L_384
.L_188:
    mov r0, #0xa
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_192:
    cmp r2, #0x6
    bne .L_1c8
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r1, [r1]
    ldr r2, _LIT4
    ldr r2, [r2]
    bl func_0207be90
    cmp r0, #0x3
    bne .L_1ac
    b .L_384
.L_1ac:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_1bc
    b .L_384
.L_1bc:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_1c8:
    cmp r2, #0x2
    bne .L_1f2
    bl func_0207bec8
    cmp r0, #0x3
    bne .L_1d6
    b .L_384
.L_1d6:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_1e6
    b .L_384
.L_1e6:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_1f2:
    cmp r2, #0x8
    beq .L_1f8
    b .L_384
.L_1f8:
    ldr r0, _LIT5
    ldr r0, [r0]
    ldr r1, _LIT6
    ldr r1, [r1]
    ldr r2, _LIT7
    ldr r2, [r2]
    bl func_0207b9c0
    cmp r0, #0x3
    bne .L_20e
    b .L_384
.L_20e:
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_21e
    b .L_384
.L_21e:
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_22a:
    mov r2, #0x3
    ldr r0, _LIT0
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_23a
    b .L_384
.L_23a:
    mov r0, #0xb
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_244:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_300
    ldr r0, _LIT0
    ldr r2, [r0]
    cmp r2, #0x4
    bne .L_26c
    mov r2, #0x3
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    bne .L_262
    b .L_384
.L_262:
    mov r0, #0xe
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_26c:
    cmp r2, #0x6
    bne .L_29e
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r1, [r1]
    ldr r2, _LIT4
    ldr r2, [r2]
    bl func_0207be90
    cmp r0, #0x3
    beq .L_384
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_384
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_29e:
    cmp r2, #0x2
    bne .L_2c4
    bl func_0207bec8
    cmp r0, #0x3
    beq .L_384
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_384
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_2c4:
    cmp r2, #0x8
    bne .L_2f6
    ldr r0, _LIT5
    ldr r0, [r0]
    ldr r1, _LIT6
    ldr r1, [r1]
    ldr r2, _LIT7
    ldr r2, [r2]
    bl func_0207b9c0
    cmp r0, #0x3
    beq .L_384
    mov r1, #0x3
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_384
    mov r0, #0x2
    mov r1, #0x0
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_2f6:
    mov r1, #0x3
    str r1, [r0]
    add sp, #0x4
    pop {r3}
    bx r3
.L_300:
    mov r2, #0x3
    ldr r0, _LIT0
    str r2, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_384
    mov r0, #0xf
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_318:
    mov r2, #0x2
    ldrsh r0, [r0, r2]
    cmp r0, #0x0
    bne .L_344
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x2
    bne .L_384
    bl func_0207c20c
    mov r1, #0x0
    ldr r0, _LIT0
    str r1, [r0]
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_384
    mov r0, #0x14
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_344:
    mov r3, #0x3
    ldr r0, _LIT0
    str r3, [r0]
    ldr r0, _LIT1
    ldr r3, [r0]
    cmp r3, #0x0
    beq .L_384
    add r0, r2, #0x0
    blx r3
    add sp, #0x4
    pop {r3}
    bx r3
.L_35c:
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x5
    bne .L_384
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_384
    mov r0, #0x5
    blx r2
    add sp, #0x4
    pop {r3}
    bx r3
.L_376:
    ldr r0, _LIT1
    ldr r2, [r0]
    cmp r2, #0x0
    beq .L_384
    mov r0, #0x1
    mov r1, #0x0
    blx r2
.L_384:
    add sp, #0x4
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_02292558
_LIT1: .word data_ov004_0229255c
_LIT2: .word data_ov004_02292550
_LIT3: .word data_ov004_02292554
_LIT4: .word data_ov004_02292544
_LIT5: .word data_ov004_02292560
_LIT6: .word data_ov004_02292564
_LIT7: .word data_ov004_0229254c
