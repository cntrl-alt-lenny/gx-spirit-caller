; func_ov004_021fcdfc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_02094688
        .extern func_ov004_021fbacc
        .extern func_ov004_021fbb7c
        .extern func_ov004_021fc2ac
        .extern func_ov004_021fc2c0
        .global func_ov004_021fcdfc
        .arm
func_ov004_021fcdfc:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r3, _LIT0
    ldr r5, [r3]
    ldrb r4, [r5, #0xa93]
    cmp r4, #0x1
    bne .L_48
    ldr r4, [r5, #0xab0]
    strh r0, [r4]
    ldr r4, [r3]
    mov r0, r2
    ldr r4, [r4, #0xab0]
    mov r2, #0x40
    strh r1, [r4, #0x2]
    ldr r1, [r3]
    ldr r1, [r1, #0xab0]
    add r1, r1, #0x4
    bl func_02094688
    b .L_74
.L_48:
    ldr r0, [r5, #0x204]
    mov r1, #0xbc
    add r0, r0, #0x1
    str r0, [r5, #0x204]
    ldr r0, [r3]
    ldr r0, [r0, #0xab0]
    strh r1, [r0]
    ldr r0, [r3]
    ldrb r1, [r0, #0xa92]
    ldr r0, [r0, #0xab0]
    strb r1, [r0, #0x4]
.L_74:
    bl func_ov004_021fc2ac
    cmp r0, #0x5
    ldmneia sp!, {r4, r5, r6, r7, r8, pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021fbacc
    cmp r0, #0x0
    bne .L_ac
    ldr r0, _LIT0
    ldr r1, [r0]
    ldr r0, [r1, #0x204]
    add r0, r0, #0x4
    str r0, [r1, #0x204]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_ac:
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0xa93]
    cmp r0, #0x0
    ldreq r0, [r1, #0x204]
    addeq r0, r0, #0x1
    streq r0, [r1, #0x204]
    beq .L_f0
    mov r0, #0x0
    str r0, [r1, #0x204]
    bl func_ov004_021fc2c0
    cmp r0, #0x3
    ldrne r0, _LIT0
    movne r1, #0x1b
    ldrne r0, [r0]
    strneb r1, [r0, #0xa90]
    ldmneia sp!, {r4, r5, r6, r7, r8, pc}
.L_f0:
    mov r7, #0x0
    ldr r8, _LIT0
    mov r4, r7
    mov r6, #0x44
    mov r5, #0x1
.L_104:
    mov r0, r7
    bl func_ov004_021fbb7c
    cmp r0, #0x0
    ldreq r0, [r8]
    addeq r0, r0, r7, lsl #0x2
    streq r4, [r0, #0x208]
    beq .L_140
    ldr r1, [r8]
    mov r2, r6
    add r1, r1, #0x100
    mla r1, r7, r6, r1
    bl func_02094688
    ldr r0, [r8]
    add r0, r0, r7, lsl #0x2
    str r5, [r0, #0x208]
.L_140:
    add r0, r7, #0x1
    mov r0, r0, lsl #0x10
    mov r7, r0, lsr #0x10
    cmp r7, #0x2
    bcc .L_104
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_02293c6c
