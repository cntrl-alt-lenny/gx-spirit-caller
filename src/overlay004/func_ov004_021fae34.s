; func_ov004_021fae34 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_02293c48
        .extern func_02093bfc
        .extern func_02094688
        .extern func_020a1da0
        .extern func_020a39ec
        .extern func_ov004_021face4
        .extern func_ov004_021fae0c
        .extern func_ov004_021fae20
        .extern func_ov004_021fb3f0
        .extern func_ov004_021fb4d4
        .extern func_ov004_021fb5b8
        .global func_ov004_021fae34
        .arm
func_ov004_021fae34:
    stmdb sp!, {r4, r5, r6, lr}
    mov r5, r0
    mov r4, r2
    cmp r1, #0xe
    addls pc, pc, r1, lsl #0x2
    b .L_334
    b .L_334
    ldmia sp!, {r4, r5, r6, pc}
    b .L_54
    b .L_dc
    ldmia sp!, {r4, r5, r6, pc}
    ldmia sp!, {r4, r5, r6, pc}
    ldmia sp!, {r4, r5, r6, pc}
    b .L_214
    ldmia sp!, {r4, r5, r6, pc}
    b .L_244
    b .L_164
    ldmia sp!, {r4, r5, r6, pc}
    b .L_28c
    b .L_2e8
    b .L_1d0
.L_54:
    bl func_ov004_021fae0c
    cmp r0, #0x2
    ldmneia sp!, {r4, r5, r6, pc}
    ldr r0, _LIT0
    ldr r6, [r0]
    bl OS_DisableIrq
    ldrh r2, [r6, #0x2]
    mov r1, #0x1
    orr r1, r2, r1, lsl r5
    strh r1, [r6, #0x2]
    bl OS_RestoreIrq
    ldr r1, _LIT0
    sub r3, r5, #0x1
    mov r0, #0x1e
    mul r0, r3, r0
    ldr r2, [r1]
    add r3, r2, #0x24
    ldrb r2, [r4, #0xa]
    add ip, r3, r0
    strb r2, [r3, r0]
    ldrb r2, [r4, #0xb]
    strb r2, [ip, #0x1]
    ldrb r2, [r4, #0xc]
    strb r2, [ip, #0x2]
    ldrb r2, [r4, #0xd]
    strb r2, [ip, #0x3]
    ldrb r2, [r4, #0xe]
    strb r2, [ip, #0x4]
    ldrb r2, [r4, #0xf]
    strb r2, [ip, #0x5]
    ldr r1, [r1]
    add r0, r1, r0
    strh r5, [r0, #0x2a]
    ldmia sp!, {r4, r5, r6, pc}
.L_dc:
    bl func_ov004_021face4
    cmp r0, #0x6
    ldmeqia sp!, {r4, r5, r6, pc}
    mov r0, #0x1
    mvn r0, r0, lsl r5
    mov r4, r0, lsl #0x10
    bl OS_DisableIrq
    ldr r1, _LIT0
    ldr r3, [r1]
    ldrh r2, [r3, #0x2]
    and r2, r2, r4, lsr #0x10
    strh r2, [r3, #0x2]
    ldr r3, [r1]
    ldrh r2, [r3, #0x4]
    and r2, r2, r4, lsr #0x10
    strh r2, [r3, #0x4]
    ldr r3, [r1]
    ldrh r2, [r3, #0x6]
    and r2, r2, r4, lsr #0x10
    strh r2, [r3, #0x6]
    ldr r3, [r1]
    ldrh r2, [r3, #0x8]
    and r2, r2, r4, lsr #0x10
    strh r2, [r3, #0x8]
    ldr r3, [r1]
    ldrh r2, [r3, #0xa]
    and r2, r2, r4, lsr #0x10
    strh r2, [r3, #0xa]
    ldr r2, [r1]
    ldrh r1, [r2, #0xc]
    and r1, r1, r4, lsr #0x10
    strh r1, [r2, #0xc]
    bl OS_RestoreIrq
    ldmia sp!, {r4, r5, r6, pc}
.L_164:
    bl func_ov004_021fae0c
    cmp r0, #0x2
    beq .L_17c
    mov r0, r5
    bl func_ov004_021fb4d4
    ldmia sp!, {r4, r5, r6, pc}
.L_17c:
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r3, [r0]
    mov r0, r5
    ldrh r2, [r3, #0x4]
    orr r1, r2, r1, lsl r5
    strh r1, [r3, #0x4]
    bl func_ov004_021fb5b8
    mov r0, r5
    bl func_020a1da0
    cmp r0, #0x0
    ldmeqia sp!, {r4, r5, r6, pc}
    ldr r1, _LIT0
    sub r2, r5, #0x1
    ldr r3, [r1]
    mov r1, #0x1e
    add r3, r3, #0xe
    mla r1, r2, r1, r3
    mov r2, #0x16
    bl func_02094688
    ldmia sp!, {r4, r5, r6, pc}
.L_1d0:
    ldr r0, _LIT0
    mov r4, #0x1
    ldr r3, [r0]
    mvn r1, r4, lsl r5
    ldrh r2, [r3, #0x4]
    and r1, r2, r1
    strh r1, [r3, #0x4]
    ldr r1, [r0]
    ldrh r0, [r1, #0x6]
    orr r0, r0, r4, lsl r5
    strh r0, [r1, #0x6]
    bl func_ov004_021fae0c
    cmp r0, #0x3
    ldmneia sp!, {r4, r5, r6, pc}
    mov r0, r5
    bl func_ov004_021fb3f0
    ldmia sp!, {r4, r5, r6, pc}
.L_214:
    ldr r0, _LIT0
    mov r4, #0x1
    ldr r3, [r0]
    mvn r1, r4, lsl r5
    ldrh r2, [r3, #0x8]
    and r1, r2, r1
    strh r1, [r3, #0x8]
    ldr r1, [r0]
    ldrh r0, [r1, #0xa]
    orr r0, r0, r4, lsl r5
    strh r0, [r1, #0xa]
    ldmia sp!, {r4, r5, r6, pc}
.L_244:
    ldr r0, _LIT0
    mov r4, #0x1
    ldr r3, [r0]
    mvn r1, r4, lsl r5
    ldrh r2, [r3, #0xa]
    and r1, r2, r1
    strh r1, [r3, #0xa]
    ldr r2, [r0]
    ldrh r1, [r2, #0xc]
    orr r1, r1, r4, lsl r5
    strh r1, [r2, #0xc]
    ldr r0, [r0]
    ldrh r1, [r0, #0x2]
    ldrh r0, [r0, #0xc]
    cmp r1, r0
    ldmneia sp!, {r4, r5, r6, pc}
    bl func_020a39ec
    ldmia sp!, {r4, r5, r6, pc}
.L_28c:
    bl func_ov004_021fae0c
    cmp r0, #0x4
    bne .L_2a4
    mov r0, #0x5
    bl func_ov004_021fae20
    b .L_2ac
.L_2a4:
    mov r0, #0x0
    bl func_ov004_021fae20
.L_2ac:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1b000
    ldr r1, [r0, #0x144]
    cmp r1, #0x0
    movne r1, #0x0
    strne r1, [r0, #0x144]
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1b000
    ldr r1, [r0, #0x140]
    cmp r1, #0x0
    movne r1, #0x0
    strne r1, [r0, #0x140]
    ldmia sp!, {r4, r5, r6, pc}
.L_2e8:
    ldrh r0, [r4]
    cmp r0, #0x8
    bgt .L_320
    cmp r0, #0x8
    ldmgeia sp!, {r4, r5, r6, pc}
    cmp r0, #0x2
    ldmgtia sp!, {r4, r5, r6, pc}
    cmp r0, #0x1
    ldmltia sp!, {r4, r5, r6, pc}
    cmp r0, #0x1
    beq .L_328
    cmp r0, #0x2
    beq .L_328
    ldmia sp!, {r4, r5, r6, pc}
.L_320:
    cmp r0, #0x9
    ldmneia sp!, {r4, r5, r6, pc}
.L_328:
    mov r0, #0x7
    bl func_ov004_021fae20
    ldmia sp!, {r4, r5, r6, pc}
.L_334:
    bl func_02093bfc
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293c48
