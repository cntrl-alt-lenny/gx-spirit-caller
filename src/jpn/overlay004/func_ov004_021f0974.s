; func_ov004_021f0974 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209390
        .extern data_ov004_02209398
        .extern data_ov004_022093a0
        .extern data_ov004_022093a8
        .extern data_ov004_02209448
        .extern data_ov004_022097f0
        .extern data_ov004_02293970
        .extern func_0208bcf8
        .extern func_ov004_021ff8d0
        .extern func_ov004_021ff9f0
        .global func_ov004_021f0974
        .arm
func_ov004_021f0974:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x8
    ldr r0, _LIT0
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    addeq sp, sp, #0x8
    moveq r0, #0xe
    ldmeqia sp!, {r4, r5, r6, pc}
    ldr r0, _LIT1
    mov r1, #0x1d
    ldrh r0, [r0]
    bl func_0208bcf8
    ldr r1, _LIT2
    add r4, sp, #0x0
    ldrh ip, [r1]
    ldrh r3, [r1, #0x2]
    ldrh r2, [r1, #0x4]
    ldrh r1, [r1, #0x6]
    mov r5, r0
    strh ip, [sp]
    strh r3, [sp, #0x2]
    strh r2, [sp, #0x4]
    strh r1, [sp, #0x6]
    mov r6, #0x0
.L_60:
    cmp r5, #0x2
    beq .L_8c
    cmp r5, #0x6
    beq .L_8c
    mov r0, r4
    bl func_ov004_021ff8d0
    cmp r0, #0x0
    ldrne r0, _LIT3
    addne sp, sp, #0x8
    ldrneb r0, [r0, r5]
    ldmneia sp!, {r4, r5, r6, pc}
.L_8c:
    ldrh r0, [sp, #0x2]
    add r6, r6, #0x1
    cmp r6, #0x4
    add r0, r0, #0x1d
    strh r0, [sp, #0x2]
    add r5, r5, #0x1
    blt .L_60
    ldr r0, _LIT1
    mov r1, #0x1d
    ldrh r0, [r0]
    bl func_0208bcf8
    mov r3, #0x0
.L_bc:
    cmp r0, #0x2
    bne .L_160
    ldr r1, _LIT4
    mov r0, #0x1d
    ldrh r2, [r1, #0x2]
    mul r4, r3, r0
    strh r2, [sp, #0x2]
    ldrh r5, [r1]
    ldrh r3, [r1, #0x4]
    ldrh r2, [r1, #0x6]
    ldrh r0, [sp, #0x2]
    strh r5, [sp]
    strh r3, [sp, #0x4]
    add r1, r0, r4
    add r0, sp, #0x0
    strh r2, [sp, #0x6]
    strh r1, [sp, #0x2]
    bl func_ov004_021ff8d0
    cmp r0, #0x0
    addne sp, sp, #0x8
    movne r0, #0x2
    ldmneia sp!, {r4, r5, r6, pc}
    ldr r1, _LIT5
    add r0, sp, #0x0
    ldrh r2, [r1, #0x2]
    ldrh ip, [r1]
    ldrh r5, [r1, #0x4]
    strh r2, [sp, #0x2]
    ldrh r3, [r1, #0x6]
    ldrh r2, [sp, #0x2]
    strh ip, [sp]
    strh r5, [sp, #0x4]
    add r1, r2, r4
    strh r3, [sp, #0x6]
    strh r1, [sp, #0x2]
    bl func_ov004_021ff8d0
    cmp r0, #0x0
    beq .L_170
    add sp, sp, #0x8
    mov r0, #0x3
    ldmia sp!, {r4, r5, r6, pc}
.L_160:
    add r3, r3, #0x1
    cmp r3, #0x4
    add r0, r0, #0x1
    blt .L_bc
.L_170:
    ldr r0, _LIT1
    mov r1, #0x1d
    ldrh r0, [r0]
    bl func_0208bcf8
    mov r3, #0x0
.L_184:
    cmp r0, #0x6
    bne .L_228
    ldr r1, _LIT4
    mov r0, #0x1d
    ldrh r2, [r1, #0x2]
    mul r4, r3, r0
    strh r2, [sp, #0x2]
    ldrh r5, [r1]
    ldrh r3, [r1, #0x4]
    ldrh r2, [r1, #0x6]
    ldrh r0, [sp, #0x2]
    strh r5, [sp]
    strh r3, [sp, #0x4]
    add r1, r0, r4
    add r0, sp, #0x0
    strh r2, [sp, #0x6]
    strh r1, [sp, #0x2]
    bl func_ov004_021ff8d0
    cmp r0, #0x0
    addne sp, sp, #0x8
    movne r0, #0x7
    ldmneia sp!, {r4, r5, r6, pc}
    ldr r1, _LIT5
    add r0, sp, #0x0
    ldrh r2, [r1, #0x2]
    ldrh ip, [r1]
    ldrh r5, [r1, #0x4]
    strh r2, [sp, #0x2]
    ldrh r3, [r1, #0x6]
    ldrh r2, [sp, #0x2]
    strh ip, [sp]
    strh r5, [sp, #0x4]
    add r1, r2, r4
    strh r3, [sp, #0x6]
    strh r1, [sp, #0x2]
    bl func_ov004_021ff8d0
    cmp r0, #0x0
    beq .L_238
    add sp, sp, #0x8
    mov r0, #0x8
    ldmia sp!, {r4, r5, r6, pc}
.L_228:
    add r3, r3, #0x1
    cmp r3, #0x4
    add r0, r0, #0x1
    blt .L_184
.L_238:
    ldr r5, _LIT6
    mov r4, #0x0
.L_240:
    mov r0, r5
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    addne sp, sp, #0x8
    addne r0, r4, #0xb
    ldmneia sp!, {r4, r5, r6, pc}
    add r4, r4, #0x1
    cmp r4, #0x3
    add r5, r5, #0x8
    blt .L_240
    mov r0, #0xe
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_022097f0
_LIT1: .word data_ov004_02293970
_LIT2: .word data_ov004_02209390
_LIT3: .word data_ov004_022093a8
_LIT4: .word data_ov004_022093a0
_LIT5: .word data_ov004_02209398
_LIT6: .word data_ov004_02209448
