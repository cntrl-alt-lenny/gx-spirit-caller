; func_ov004_021e1460 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02292610
        .extern data_ov004_02292710
        .extern data_ov004_02292774
        .extern data_ov004_0229280c
        .extern func_020a7274
        .extern func_020a72e0
        .extern func_ov004_021df19c
        .extern func_ov004_021e1acc
        .global func_ov004_021e1460
        .thumb
func_ov004_021e1460:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x14
    add r1, r0, #0x0
    add r1, #0x8
    str r1, [sp, #0x8]
    mov r2, #0x0
    str r2, [sp, #0x4]
    ldrh r2, [r0]
    asr r3, r2, #0x8
    mov r0, #0xff
    and r3, r0
    lsl r2, r2, #0x8
    ldr r0, _LIT0
    and r2, r0
    orr r3, r2
    lsl r0, r3, #0x10
    lsr r0, r0, #0x10
    add r0, r1, r0
    str r0, [sp]
    add r0, sp, #0x8
    ldr r1, [sp]
    add r2, sp, #0xc
    add r3, sp, #0x10
    bl func_ov004_021e1acc
    add r5, r0, #0x0
    cmp r5, #0x0
    bne .L_3a
    b .L_19e
.L_3a:
    mov r7, #0x0
.L_3c:
    ldr r0, [sp, #0xc]
    ldr r1, _LIT1
    sub r1, r0, r1
    cmp r1, #0x9
    bls .L_48
    b .L_18a
.L_48:
    add r1, r1, r1
    add r1, pc
    ldrh r1, [r1, #0x8]
    lsl r1, r1, #0x10
    asr r1, r1, #0x10
    add r1, pc
    bx r1
.L_56:
    .short .L_6a - .L_56 + 1
    .short .L_88 - .L_56 + 1
    .short .L_a2 - .L_56 + 1
    .short .L_c8 - .L_56 + 1
    .short .L_ee - .L_56 + 1
    .short .L_108 - .L_56 + 1
    .short .L_108 - .L_56 + 1
    .short .L_108 - .L_56 + 1
    .short .L_108 - .L_56 + 1
    .short .L_168 - .L_56 + 1
.L_6a:
    ldr r2, _LIT2
    add r0, r7, #0x0
    add r1, r7, #0x0
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    ldr r0, _LIT2
    add r1, r5, #0x0
    ldr r2, [sp, #0x10]
    bl func_020a7274
    mov r0, #0x1
    str r0, [sp, #0x4]
    b .L_18a
.L_88:
    ldrh r1, [r5]
    asr r2, r1, #0x8
    mov r0, #0xff
    and r2, r0
    lsl r1, r1, #0x8
    ldr r0, _LIT0
    and r1, r0
    orr r2, r1
    lsl r0, r2, #0x10
    lsr r1, r0, #0x10
    ldr r0, _LIT2
    str r1, [r0, #0x2c]
    b .L_18a
.L_a2:
    ldrh r1, [r5]
    asr r2, r1, #0x8
    mov r0, #0xff
    and r2, r0
    lsl r1, r1, #0x8
    ldr r0, _LIT0
    and r1, r0
    orr r2, r1
    lsl r0, r2, #0x10
    lsr r1, r0, #0x10
    add r3, r7, #0x0
    ldr r2, _LIT3
.L_ba:
    ldr r0, _LIT4
    str r1, [r2, r0]
    add r2, #0x28
    add r3, r3, #0x1
    cmp r3, #0x4
    blt .L_ba
    b .L_18a
.L_c8:
    ldrh r1, [r5]
    asr r2, r1, #0x8
    mov r0, #0xff
    and r2, r0
    lsl r1, r1, #0x8
    ldr r0, _LIT0
    and r1, r0
    orr r2, r1
    lsl r0, r2, #0x10
    lsr r2, r0, #0x10
    add r1, r7, #0x0
    ldr r3, _LIT3
.L_e0:
    ldr r0, _LIT5
    str r2, [r3, r0]
    add r3, #0x28
    add r1, r1, #0x1
    cmp r1, #0x4
    blt .L_e0
    b .L_18a
.L_ee:
    ldrh r1, [r5]
    asr r2, r1, #0x8
    mov r0, #0xff
    and r2, r0
    lsl r1, r1, #0x8
    ldr r0, _LIT0
    and r1, r0
    orr r2, r1
    lsl r0, r2, #0x10
    lsr r1, r0, #0x10
    ldr r0, _LIT2
    str r1, [r0, #0x30]
    b .L_18a
.L_108:
    ldr r1, _LIT6
    sub r1, r0, r1
    mov r0, #0x28
    mul r1, r0
    ldr r0, _LIT7
    add r0, r0, r1
    add r1, r7, #0x0
    mov r2, #0x20
    bl func_020a72e0
    ldr r0, _LIT2
    ldr r0, [r0, #0x5c]
    cmp r0, #0x1
    bne .L_150
    ldr r1, [sp, #0xc]
    ldr r0, _LIT6
    sub r1, r1, r0
    mov r0, #0x28
    mul r1, r0
    ldr r0, _LIT7
    add r4, r0, r1
    add r6, r7, #0x0
    ldr r0, [sp, #0x10]
    cmp r0, #0x0
    ble .L_18a
.L_13a:
    add r0, r4, #0x0
    ldrsb r1, [r5, r7]
    add r5, r5, #0x1
    bl func_ov004_021df19c
    add r4, r4, r0
    add r6, r6, #0x1
    ldr r0, [sp, #0x10]
    cmp r6, r0
    blt .L_13a
    b .L_18a
.L_150:
    ldr r1, [sp, #0xc]
    ldr r0, _LIT6
    sub r1, r1, r0
    mov r0, #0x28
    mul r1, r0
    ldr r0, _LIT7
    add r0, r0, r1
    add r1, r5, #0x0
    ldr r2, [sp, #0x10]
    bl func_020a7274
    b .L_18a
.L_168:
    ldr r2, _LIT8
    add r0, r7, #0x0
    add r1, r7, #0x0
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    stmia r2!, {r0, r1}
    ldr r0, _LIT8
    add r1, r5, #0x0
    ldr r2, [sp, #0x10]
    bl func_020a7274
.L_18a:
    add r0, sp, #0x8
    ldr r1, [sp]
    add r2, sp, #0xc
    add r3, sp, #0x10
    bl func_ov004_021e1acc
    add r5, r0, #0x0
    cmp r5, #0x0
    beq .L_19e
    b .L_3c
.L_19e:
    ldr r0, [sp, #0x4]
    add sp, #0x14
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word 0x0000ff00
_LIT1: .word 0x00000201
_LIT2: .word data_ov004_02292710
_LIT3: .word data_ov004_02292610
_LIT4: .word 0x0000015c
_LIT5: .word 0x00000160
_LIT6: .word 0x00000206
_LIT7: .word data_ov004_02292774
_LIT8: .word data_ov004_0229280c
