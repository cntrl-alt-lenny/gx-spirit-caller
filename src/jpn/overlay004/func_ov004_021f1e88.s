; func_ov004_021f1e88 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293964
        .extern data_ov004_02293970
        .extern data_ov004_02293974
        .extern func_ov004_021e7744
        .extern func_ov004_021f01b0
        .extern func_ov004_021f0778
        .extern func_ov004_021f0824
        .extern func_ov004_021f18f8
        .extern func_ov004_021f1c84
        .extern func_ov004_021f1e04
        .extern func_ov004_021f8988
        .extern func_ov004_021ffac8
        .extern func_ov004_021ffaec
        .extern func_ov004_021ffb10
        .extern func_ov004_02200900
        .global func_ov004_021f1e88
        .arm
func_ov004_021f1e88:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldr r0, [r1, #0x38]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldrb r0, [r1, #0x45]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021f1e04
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x1
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_64
    ldr r0, _LIT1
    ldrb r0, [r0]
    bl func_ov004_021f1c84
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_64:
    mov r0, #0x2
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_9c
    mov r0, #0x7
    bl func_ov004_021f8988
    ldr r1, _LIT0
    ldr r0, _LIT2
    ldr r1, [r1]
    mov r2, #0xd
    strb r2, [r1, #0x40]
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_9c:
    mov r0, #0x200
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_124
    ldr r0, _LIT3
    ldrh r0, [r0]
    cmp r0, #0x91
    bne .L_f4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x47]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x47]
    ldmia sp!, {pc}
.L_f4:
    mov r0, #0x13
    bl func_ov004_021f8988
    mov r0, #0x0
    ldr r1, _LIT4
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_124:
    mov r0, #0x200
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x47]
    ldmneia sp!, {pc}
    mov r0, #0x100
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_1d0
    ldr r0, _LIT3
    ldrh r0, [r0]
    cmp r0, #0x0
    bne .L_1a0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x47]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x47]
    ldmia sp!, {pc}
.L_1a0:
    mov r0, #0x13
    bl func_ov004_021f8988
    mov r0, #0x0
    ldr r1, _LIT5
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_1d0:
    mov r0, #0x100
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x47]
    ldmneia sp!, {pc}
    mov r0, #0x40
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_214
    mov r0, #0x1
    bl func_ov004_021f01b0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_214:
    mov r0, #0x40
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x47]
    ldmneia sp!, {pc}
    mov r0, #0x80
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_258
    mov r0, #0x3
    bl func_ov004_021f01b0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_258:
    mov r0, #0x80
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x47]
    ldmneia sp!, {pc}
    mov r0, #0x20
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_29c
    mov r0, #0x0
    bl func_ov004_021f01b0
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_29c:
    mov r0, #0x10
    bl func_ov004_021ffaec
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x2
    bl func_ov004_021f01b0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293974
_LIT1: .word data_ov004_02293964
_LIT2: .word func_ov004_021f18f8
_LIT3: .word data_ov004_02293970
_LIT4: .word func_ov004_021f0778
_LIT5: .word func_ov004_021f0824
