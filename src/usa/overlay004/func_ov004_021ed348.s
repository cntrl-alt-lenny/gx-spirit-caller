; func_ov004_021ed348 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_0208bca0
        .extern func_0208bcf8
        .extern func_ov004_021e340c
        .extern func_ov004_021e3424
        .extern func_ov004_021e39a4
        .extern func_ov004_021ec984
        .extern func_ov004_021eca50
        .extern func_ov004_021ecaf0
        .extern func_ov004_021ece90
        .extern func_ov004_021f768c
        .extern func_ov004_021f76a0
        .extern func_ov004_021f8988
        .extern func_ov004_02200900
        .global func_ov004_021ed348
        .arm
func_ov004_021ed348:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldr r0, [r1, #0x38]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldrb r0, [r1, #0x55]
    cmp r0, #0x0
    subne r0, r0, #0x1
    strneb r0, [r1, #0x55]
    bl func_ov004_021f768c
    cmp r0, #0x7
    addls pc, pc, r0, lsl #0x2
    b .L_2a8
    b .L_2a8
    b .L_60
    b .L_7c
    b .L_d8
    b .L_198
    b .L_298
    b .L_210
    b .L_298
.L_60:
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x57]
    bl func_ov004_021e340c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_7c:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x55]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e39a4
    bl func_ov004_021f76a0
    ldr r1, _LIT0
    ldr r1, [r1]
    ldrh r2, [r1, #0x40]
    ldrb r1, [r1, #0x53]
    mul r0, r2, r0
    bl func_0208bcf8
    ldr r1, _LIT1
    strh r0, [r1]
    bl func_ov004_021ece90
    ldr r0, _LIT0
    mov r1, #0x4
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x55]
    ldmia sp!, {pc}
.L_d8:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x57]
    bl func_ov004_021e3424
    bl func_ov004_021f76a0
    ldr r1, _LIT0
    ldr r1, [r1]
    ldrh r2, [r1, #0x40]
    ldrb r1, [r1, #0x53]
    mul r0, r2, r0
    bl func_0208bcf8
    ldr r1, _LIT1
    strh r0, [r1]
    mov r0, #0x13
    bl func_ov004_021f8988
    bl func_ov004_021ece90
    ldr r0, _LIT1
    mov r1, #0x1c
    ldrh r0, [r0]
    bl func_0208bca0
    cmp r0, #0x0
    bne .L_140
    bl func_ov004_021ec984
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_140:
    cmp r0, #0xe
    bge .L_170
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_170:
    mov r0, #0x0
    ldr r1, _LIT3
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_198:
    ldr r0, _LIT1
    ldrh r0, [r0]
    cmp r0, #0x0
    bne .L_1e0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x58]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x58]
    ldmia sp!, {pc}
.L_1e0:
    mov r0, #0x13
    bl func_ov004_021f8988
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_210:
    ldr r0, _LIT0
    ldr r2, [r0]
    ldrb r0, [r2, #0x51]
    cmp r0, #0x4
    bls .L_238
    ldr r0, _LIT1
    ldrh r1, [r2, #0x40]
    ldrh r0, [r0]
    cmp r0, r1
    bne .L_268
.L_238:
    ldrb r0, [r2, #0x58]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x58]
    ldmia sp!, {pc}
.L_268:
    mov r0, #0x13
    bl func_ov004_021f8988
    mov r0, #0x0
    ldr r1, _LIT3
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_298:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x58]
.L_2a8:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293954
_LIT1: .word data_ov004_02293950
_LIT2: .word func_ov004_021ecaf0
_LIT3: .word func_ov004_021eca50
