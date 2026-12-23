; func_ov004_021e1e14 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220a348
        .extern data_ov004_022925a0
        .extern data_ov004_022925a8
        .extern data_ov004_022925c8
        .extern data_ov004_022925ec
        .extern data_ov004_02292600
        .extern data_ov004_0229261c
        .extern data_ov004_022926a4
        .extern func_02091768
        .extern func_020933bc
        .extern func_02093454
        .extern func_0209360c
        .extern func_020a7368
        .extern func_020aadf8
        .extern func_ov004_021df114
        .extern func_ov004_021df374
        .extern func_ov004_021df3ec
        .extern func_ov004_021df400
        .extern func_ov004_021df42c
        .extern func_ov004_021e2100
        .extern func_ov004_021e25b8
        .extern func_ov004_021e2600
        .extern func_ov004_021e2938
        .extern func_ov004_021e2a44
        .global func_ov004_021e1e14
        .thumb
func_ov004_021e1e14:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x9c
    mov r0, #0x0
    str r0, [sp, #0x18]
    mvn r4, r0
    str r0, [sp, #0x48]
    ldr r0, _LIT0
    ldr r0, [r0]
    str r0, [sp, #0x10]
    mov r1, #0x30
    mul r0, r1
    str r0, [sp, #0x10]
    add r0, #0x34
    str r0, [sp, #0x10]
    mov r0, #0x1
    ldr r1, [sp, #0x10]
    bl func_ov004_021df400
    str r0, [sp, #0x14]
    cmp r0, #0x0
    bne .L_2c
    b .L_2a0
.L_2c:
    mov r0, #0x1
    ldr r1, [sp, #0x10]
    bl func_ov004_021df400
    str r0, [sp, #0x18]
    cmp r0, #0x0
    bne .L_3c
    b .L_2a0
.L_3c:
    mov r0, #0x0
    str r0, [sp, #0x4]
    str r0, [sp, #0x44]
    str r0, [sp, #0x3c]
    str r0, [sp, #0x38]
    add r6, sp, #0x6c
    str r0, [sp, #0x34]
    lsl r7, r0, #0x0
    str r0, [sp, #0x28]
    str r0, [sp, #0x2c]
    str r0, [sp, #0x30]
    str r0, [sp, #0x40]
    b .L_268
.L_56:
    bl func_ov004_021df42c
    ldr r1, _LIT1
    ldr r1, [r1]
    cmp r0, r1
    bcc .L_64
    b .L_278
.L_64:
    ldr r0, [sp, #0x28]
    lsl r1, r0, #0x0
    lsl r2, r0, #0x0
    ldr r3, _LIT2
    bl func_ov004_021e2938
    cmp r0, #0x0
    bne .L_7a
    mov r0, #0x1
    mvn r4, r0
    b .L_2a0
.L_7a:
    add r0, r6, #0x0
    bl func_0209360c
    mov r0, #0x13
    str r0, [sp]
    add r0, r6, #0x0
    ldr r1, _LIT3
    ldr r2, [sp, #0x2c]
    ldr r3, _LIT4
    bl func_02093454
    mov r5, #0x1
    ldr r4, [sp, #0x30]
.L_94:
    mov r0, #0xa
    bl func_02091768
    bl func_ov004_021df42c
    ldr r1, _LIT1
    ldr r1, [r1]
    cmp r0, r1
    bcs .L_130
    ldr r0, _LIT5
    ldr r0, [r0]
    cmp r0, #0x0
    bne .L_130
    bl func_ov004_021e2600
    cmp r0, #0x0
    beq .L_12c
.L_b6:
    cmp r0, #0x13
    bhi .L_122
    add r0, r0, r0
    add r0, pc
    ldrh r0, [r0, #0x8]
    lsl r0, r0, #0x10
    asr r0, r0, #0x10
    add r0, pc
    bx r0
.L_c8:
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_124 - .L_c8 + 1
    .short .L_f4 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_124 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_11e - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_122 - .L_c8 + 1
    .short .L_124 - .L_c8 + 1
    .short .L_f0 - .L_c8 + 1
.L_f0:
    add r5, r7, #0x0
    b .L_124
.L_f4:
    ldr r0, _LIT6
    ldr r0, [r0]
    ldr r1, _LIT0
    ldr r1, [r1]
    bl func_ov004_021e2a44
    cmp r0, r4
    ble .L_124
    add r4, r0, #0x0
    add r0, r6, #0x0
    bl func_020933bc
    mov r0, #0x13
    str r0, [sp]
    add r0, r6, #0x0
    ldr r1, _LIT3
    ldr r2, [sp, #0x34]
    ldr r3, _LIT4
    bl func_02093454
    b .L_124
.L_11e:
    ldr r5, [sp, #0x38]
    b .L_124
.L_122:
    ldr r5, [sp, #0x3c]
.L_124:
    bl func_ov004_021e2600
    cmp r0, #0x0
    bne .L_b6
.L_12c:
    cmp r5, #0x0
    bne .L_94
.L_130:
    add r0, r6, #0x0
    bl func_020933bc
.L_136:
    bl func_ov004_021e2600
    cmp r0, #0x0
    bne .L_136
    ldr r0, _LIT5
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_148
    b .L_278
.L_148:
    ldr r0, [sp, #0x40]
    str r0, [sp, #0xc]
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r4, r0
    blt .L_15a
    mov r0, #0x5
    mvn r4, r0
    b .L_2a0
.L_15a:
    ldr r0, [sp, #0x40]
    str r0, [sp, #0x8]
    ldr r0, _LIT6
    ldr r0, [r0]
    str r0, [sp, #0x1c]
    cmp r4, #0x0
    ble .L_1f2
    ldr r0, [sp, #0x14]
    str r0, [sp, #0x20]
    add r0, #0x8
    str r0, [sp, #0x20]
    ldr r0, [sp, #0x14]
    str r0, [sp, #0x24]
    lsl r5, r0, #0x0
    add r5, #0x2c
.L_178:
    ldr r0, [sp, #0x20]
    ldr r1, [sp, #0x1c]
    add r1, #0xc
    mov r2, #0x20
    bl func_020a7368
    ldr r0, [sp, #0x1c]
    ldrh r1, [r0, #0xa]
    ldr r0, [sp, #0x24]
    str r1, [r0, #0x4]
    ldr r0, [sp, #0x1c]
    ldrh r1, [r0, #0xa]
    ldr r0, [sp, #0x24]
    add r1, r0, r1
    ldr r0, [sp, #0x44]
    strb r0, [r1, #0x8]
    ldr r0, [sp, #0x1c]
    ldrh r1, [r0, #0x2c]
    mov r0, #0x10
    and r1, r0
    cmp r1, #0x0
    beq .L_1a8
    mov r1, #0x1
    b .L_1aa
.L_1a8:
    ldr r1, [sp, #0x44]
.L_1aa:
    ldr r0, [sp, #0x24]
    strh r1, [r0, #0x32]
    ldr r0, [sp, #0x1c]
    add r0, r0, #0x4
    ldr r1, [sp, #0x1c]
    ldrb r1, [r1, #0x4]
    strb r1, [r5]
    ldrb r1, [r0, #0x1]
    strb r1, [r5, #0x1]
    ldrb r1, [r0, #0x2]
    strb r1, [r5, #0x2]
    ldrb r1, [r0, #0x3]
    strb r1, [r5, #0x3]
    ldrb r1, [r0, #0x4]
    strb r1, [r5, #0x4]
    ldrb r0, [r0, #0x5]
    strb r0, [r5, #0x5]
    ldr r0, [sp, #0x20]
    add r0, #0x30
    str r0, [sp, #0x20]
    ldr r0, [sp, #0x24]
    add r0, #0x30
    str r0, [sp, #0x24]
    add r5, #0x30
    ldr r0, [sp, #0xc]
    add r0, r0, #0x1
    str r0, [sp, #0xc]
    ldr r0, [sp, #0x8]
    add r0, r0, #0x1
    str r0, [sp, #0x8]
    ldr r0, [sp, #0x1c]
    add r0, #0xc0
    str r0, [sp, #0x1c]
    ldr r0, [sp, #0x8]
    cmp r0, r4
    blt .L_178
.L_1f2:
    ldr r0, [sp, #0x14]
    str r4, [r0]
    ldr r0, _LIT7
    ldr r0, [r0]
    cmp r0, #0x1
    beq .L_24e
    ldr r0, [sp, #0x14]
    ldr r1, [sp, #0x18]
    add r2, sp, #0x48
    bl func_ov004_021e2100
    cmp r0, #0x0
    beq .L_24e
    ldr r3, [sp, #0x48]
    ldr r0, [sp, #0x14]
    add r2, r0, #0x4
    mov r0, #0x30
    add r1, r3, #0x0
    mul r1, r0
    add r4, r2, r1
    ldr r0, _LIT8
    str r3, [r0]
    ldr r0, _LIT9
    add r1, r4, #0x4
    bl func_020aadf8
    ldr r1, _LIT10
    add r0, r4, #0x0
    add r0, #0x28
    add r4, #0x28
    ldrb r2, [r4]
    strb r2, [r1]
    ldrb r2, [r0, #0x1]
    strb r2, [r1, #0x1]
    ldrb r2, [r0, #0x2]
    strb r2, [r1, #0x2]
    ldrb r2, [r0, #0x3]
    strb r2, [r1, #0x3]
    ldrb r2, [r0, #0x4]
    strb r2, [r1, #0x4]
    ldrb r0, [r0, #0x5]
    strb r0, [r1, #0x5]
    add r0, sp, #0x4c
    bl func_ov004_021df374
    b .L_278
.L_24e:
    ldr r0, [sp, #0x18]
    ldr r1, [sp, #0x14]
    ldr r2, [sp, #0x10]
    bl func_020a7368
    mov r1, #0x2
    ldr r0, _LIT7
    str r1, [r0]
    bl func_ov004_021df114
    ldr r0, [sp, #0x4]
    add r0, r0, #0x1
    str r0, [sp, #0x4]
.L_268:
    ldr r0, [sp, #0x4]
    cmp r0, #0x1e
    bge .L_278
    ldr r0, _LIT5
    ldr r0, [r0]
    cmp r0, #0x0
    bne .L_278
    b .L_56
.L_278:
    ldr r0, [sp, #0x4]
    cmp r0, #0x1e
    bge .L_28a
    bl func_ov004_021df42c
    ldr r1, _LIT1
    ldr r1, [r1]
    cmp r0, r1
    bls .L_290
.L_28a:
    mov r0, #0x2
    mvn r4, r0
    b .L_2a0
.L_290:
    ldr r0, _LIT5
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_29e
    mov r0, #0x7
    mvn r4, r0
    b .L_2a0
.L_29e:
    mov r4, #0x1
.L_2a0:
    ldr r0, [sp, #0x14]
    cmp r0, #0x0
    beq .L_2aa
    bl func_ov004_021df3ec
.L_2aa:
    ldr r0, [sp, #0x18]
    cmp r0, #0x0
    beq .L_2b4
    bl func_ov004_021df3ec
.L_2b4:
    add r0, r4, #0x0
    add sp, #0x9c
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_02292600
_LIT1: .word data_ov004_0220a348
_LIT2: .word 0x0030bffe
_LIT3: .word 0x000ffb10
_LIT4: .word func_ov004_021e25b8
_LIT5: .word data_ov004_022925a0
_LIT6: .word data_ov004_022925ec
_LIT7: .word data_ov004_022925c8
_LIT8: .word data_ov004_022925a8
_LIT9: .word data_ov004_022926a4
_LIT10: .word data_ov004_0229261c
