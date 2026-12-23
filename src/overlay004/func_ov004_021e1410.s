; func_ov004_021e1410 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02292788
        .extern data_ov004_022927b0
        .extern data_ov004_02292830
        .extern data_ov004_02292970
        .extern data_ov004_022929d4
        .extern data_ov004_02292a6c
        .extern func_020a7368
        .extern func_020aaddc
        .extern func_020aadf8
        .extern func_ov004_021e15a4
        .global func_ov004_021e1410
        .thumb
func_ov004_021e1410:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x34
    mov r0, #0x1
    str r0, [sp]
    ldr r0, _LIT0
    ldr r1, _LIT1
    bl func_020aadf8
    ldr r1, _LIT1
    ldr r0, [r1, #0x2c]
    cmp r0, #0x3
    bls .L_1a
    b .L_16c
.L_1a:
    add r0, r0, r0
    add r0, pc
    ldrh r0, [r0, #0x8]
    lsl r0, r0, #0x10
    asr r0, r0, #0x10
    add r0, pc
    bx r0
.L_28:
    .short .L_30 - .L_28 + 1
    .short .L_38 - .L_28 + 1
    .short .L_13c - .L_28 + 1
    .short .L_154 - .L_28 + 1
.L_30:
    mov r1, #0x0
    ldr r0, _LIT0
    str r1, [r0, #0x20]
    b .L_172
.L_38:
    ldr r0, [r1, #0x30]
    cmp r0, #0x0
    bne .L_46
    mov r0, #0x6
    mvn r0, r0
    str r0, [sp]
    b .L_172
.L_46:
    ldr r6, _LIT0
    str r0, [r6, #0x24]
    mov r0, #0x0
    str r0, [sp, #0x4]
    add r5, sp, #0x10
    ldr r7, _LIT2
    ldr r4, _LIT3
    mov r0, #0x6
    mvn r0, r0
    str r0, [sp, #0xc]
    ldr r0, [sp, #0x4]
    str r0, [sp, #0x8]
.L_5e:
    add r0, r5, #0x0
    add r1, r7, #0x0
    mov r2, #0x20
    bl func_020a7368
    ldr r1, [sp, #0x8]
    add r0, sp, #0x30
    strb r1, [r0]
    add r0, r5, #0x0
    bl func_020aaddc
    cmp r0, #0x10
    bhi .L_9a
    cmp r0, #0xa
    bcc .L_8a
    cmp r0, #0xa
    beq .L_c4
    cmp r0, #0xd
    beq .L_d4
    cmp r0, #0x10
    beq .L_fe
    b .L_128
.L_8a:
    cmp r0, #0x0
    bhi .L_94
    cmp r0, #0x0
    beq .L_12c
    b .L_128
.L_94:
    cmp r0, #0x5
    beq .L_aa
    b .L_128
.L_9a:
    cmp r0, #0x1a
    bhi .L_a4
    cmp r0, #0x1a
    beq .L_ee
    b .L_128
.L_a4:
    cmp r0, #0x20
    beq .L_118
    b .L_128
.L_aa:
    mov r0, #0x1
    str r0, [r6, #0x20]
    ldrb r0, [r5]
    strb r0, [r4]
    ldrb r0, [r5, #0x1]
    strb r0, [r4, #0x1]
    ldrb r0, [r5, #0x2]
    strb r0, [r4, #0x2]
    ldrb r0, [r5, #0x3]
    strb r0, [r4, #0x3]
    ldrb r0, [r5, #0x4]
    strb r0, [r4, #0x4]
    b .L_12c
.L_c4:
    mov r0, #0x1
    str r0, [r6, #0x20]
    add r0, r4, #0x0
    add r1, r5, #0x0
    mov r2, #0xa
    bl func_ov004_021e15a4
    b .L_12c
.L_d4:
    mov r0, #0x2
    str r0, [r6, #0x20]
    add r3, r5, #0x0
    add r2, r4, #0x0
    mov r1, #0xd
.L_de:
    ldrb r0, [r3]
    add r3, r3, #0x1
    strb r0, [r2]
    add r2, r2, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_de
    b .L_12c
.L_ee:
    mov r0, #0x2
    str r0, [r6, #0x20]
    add r0, r4, #0x0
    add r1, r5, #0x0
    mov r2, #0x1a
    bl func_ov004_021e15a4
    b .L_12c
.L_fe:
    mov r0, #0x3
    str r0, [r6, #0x20]
    add r3, r5, #0x0
    add r2, r4, #0x0
    mov r1, #0x10
.L_108:
    ldrb r0, [r3]
    add r3, r3, #0x1
    strb r0, [r2]
    add r2, r2, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_108
    b .L_12c
.L_118:
    mov r0, #0x3
    str r0, [r6, #0x20]
    add r0, r4, #0x0
    add r1, r5, #0x0
    mov r2, #0x20
    bl func_ov004_021e15a4
    b .L_12c
.L_128:
    ldr r0, [sp, #0xc]
    str r0, [sp]
.L_12c:
    add r7, #0x28
    add r4, #0x20
    ldr r0, [sp, #0x4]
    add r0, r0, #0x1
    str r0, [sp, #0x4]
    cmp r0, #0x4
    blt .L_5e
    b .L_172
.L_13c:
    mov r1, #0x4
    ldr r0, _LIT0
    str r1, [r0, #0x20]
    ldr r4, _LIT4
    ldr r3, _LIT5
    mov r2, #0x8
.L_148:
    ldmia r3!, {r0, r1}
    stmia r4!, {r0, r1}
    sub r2, r2, #0x1
    cmp r2, #0x0
    bne .L_148
    b .L_172
.L_154:
    mov r1, #0x5
    ldr r0, _LIT0
    str r1, [r0, #0x20]
    ldr r4, _LIT4
    ldr r3, _LIT5
    mov r2, #0x8
.L_160:
    ldmia r3!, {r0, r1}
    stmia r4!, {r0, r1}
    sub r2, r2, #0x1
    cmp r2, #0x0
    bne .L_160
    b .L_172
.L_16c:
    mov r0, #0x6
    mvn r0, r0
    str r0, [sp]
.L_172:
    ldr r0, [sp]
    add sp, #0x34
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292788
_LIT1: .word data_ov004_02292970
_LIT2: .word data_ov004_022929d4
_LIT3: .word data_ov004_022927b0
_LIT4: .word data_ov004_02292830
_LIT5: .word data_ov004_02292a6c
