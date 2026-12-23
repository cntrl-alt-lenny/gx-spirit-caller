; func_ov004_021f1b80 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bd0
        .extern data_ov004_02293bd4
        .extern func_0208bd88
        .extern func_ov004_021e3bb8
        .extern func_ov004_021f0790
        .extern func_ov004_021f09d8
        .extern func_ov004_021f0a84
        .extern func_ov004_021f1728
        .extern func_ov004_021f78ec
        .extern func_ov004_021f7900
        .extern func_ov004_021f8be8
        .extern func_ov004_02200b60
        .global func_ov004_021f1b80
        .arm
func_ov004_021f1b80:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldr r0, [r1, #0x38]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldrb r0, [r1, #0x41]
    cmp r0, #0x0
    subne r0, r0, #0x1
    strneb r0, [r1, #0x41]
    bl func_ov004_021f78ec
    cmp r0, #0x7
    addls pc, pc, r0, lsl #0x2
    b .L_298
    b .L_298
    b .L_60
    b .L_78
    b .L_d8
    b .L_198
    b .L_288
    b .L_210
    b .L_288
.L_60:
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x45]
    ldmia sp!, {pc}
.L_78:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x41]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e3bb8
    bl func_ov004_021f7900
    mov r1, #0x91
    mul r1, r0, r1
    ldr r2, _LIT1
    mov r0, r1, lsr #0x1f
    smull r1, r3, r2, r1
    mov r3, r3, asr #0x1
    ldr r1, _LIT2
    add r3, r0, r3
    strh r3, [r1]
    bl func_ov004_021f1728
    ldr r0, _LIT0
    mov r1, #0x4
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x41]
    ldmia sp!, {pc}
.L_d8:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x45]
    bl func_ov004_021f7900
    mov r1, #0x91
    mul r1, r0, r1
    ldr r2, _LIT1
    mov r0, r1, lsr #0x1f
    smull r1, r3, r2, r1
    mov r3, r3, asr #0x1
    ldr r1, _LIT2
    add r3, r0, r3
    mov r0, #0x13
    strh r3, [r1]
    bl func_ov004_021f8be8
    bl func_ov004_021f1728
    ldr r0, _LIT2
    mov r1, #0x1d
    ldrh r0, [r0]
    bl func_0208bd88
    cmp r0, #0x0
    bne .L_140
    bl func_ov004_021f0790
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_140:
    cmp r0, #0x10
    bge .L_170
    mov r0, #0x0
    ldr r1, _LIT3
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_170:
    mov r0, #0x0
    ldr r1, _LIT4
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_198:
    ldr r0, _LIT2
    ldrh r0, [r0]
    cmp r0, #0x0
    bne .L_1e0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x46]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x46]
    ldmia sp!, {pc}
.L_1e0:
    mov r0, #0x13
    bl func_ov004_021f8be8
    mov r0, #0x0
    ldr r1, _LIT3
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_210:
    ldr r0, _LIT2
    ldrh r0, [r0]
    cmp r0, #0x91
    bne .L_258
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x46]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x9
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0x46]
    ldmia sp!, {pc}
.L_258:
    mov r0, #0x13
    bl func_ov004_021f8be8
    mov r0, #0x0
    ldr r1, _LIT4
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT0
    add sp, sp, #0x4
    ldr r1, [r1]
    str r0, [r1, #0x38]
    ldmia sp!, {pc}
.L_288:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x46]
.L_298:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bd4
_LIT1: .word 0x094f2095
_LIT2: .word data_ov004_02293bd0
_LIT3: .word func_ov004_021f0a84
_LIT4: .word func_ov004_021f09d8
