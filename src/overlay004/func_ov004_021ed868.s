; func_ov004_021ed868 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022094f0
        .extern data_ov004_02209a50
        .extern data_ov004_02293bac
        .extern data_ov004_02293bb4
        .extern func_ov004_021e3690
        .extern func_ov004_021ec958
        .extern func_ov004_021ec9f4
        .extern func_ov004_021eca80
        .extern func_ov004_021ecbe4
        .extern func_ov004_021f78b0
        .extern func_ov004_021f8be8
        .extern func_ov004_021ffb78
        .extern func_ov004_021ffc50
        .extern func_ov004_021ffd28
        .extern func_ov004_021ffd4c
        .extern func_ov004_021ffd70
        .global func_ov004_021ed868
        .arm
func_ov004_021ed868:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldr r0, [r1, #0x38]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    ldrb r0, [r1, #0x57]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    ldr r0, _LIT1
    bl func_ov004_021ffc50
    cmp r0, #0x0
    beq .L_a8
    ldr r0, _LIT0
    mvn r1, #0x0
    ldr r0, [r0]
    ldr r4, _LIT2
    strb r1, [r0, #0x50]
    mov r5, #0x0
.L_58:
    mov r0, r4
    bl func_ov004_021ffc50
    cmp r0, #0x0
    beq .L_98
    cmp r5, #0x4
    ldrlt r0, _LIT0
    ldrlt r0, [r0]
    strltb r5, [r0, #0x50]
    blt .L_a8
    mov r0, #0x1
    bl func_ov004_021e3690
    ldr r0, _LIT3
    strb r5, [r0]
    bl func_ov004_021ecbe4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_98:
    add r5, r5, #0x1
    cmp r5, #0x5
    add r4, r4, #0x8
    bcc .L_58
.L_a8:
    ldr r0, _LIT1
    bl func_ov004_021ffb78
    cmp r0, #0x0
    beq .L_128
    ldr r5, _LIT2
    mov r4, #0x0
.L_c0:
    mov r0, r5
    bl func_ov004_021ffb78
    cmp r0, #0x0
    beq .L_118
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrsb r0, [r1, #0x50]
    cmp r0, r4
    bne .L_128
    ldrb r0, [r1, #0x51]
    cmp r4, r0
    blt .L_fc
    mov r0, #0x9
    bl func_ov004_021f8be8
    b .L_128
.L_fc:
    mov r0, #0x1
    bl func_ov004_021e3690
    ldr r0, _LIT3
    strb r4, [r0]
    bl func_ov004_021ecbe4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_118:
    add r4, r4, #0x1
    cmp r4, #0x4
    add r5, r5, #0x8
    blt .L_c0
.L_128:
    mov r0, #0x1
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_14c
    mov r0, #0x1
    bl func_ov004_021e3690
    bl func_ov004_021f78b0
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_14c:
    mov r0, #0x2
    bl func_ov004_021ffd70
    cmp r0, #0x0
    beq .L_16c
    mov r0, #0x0
    bl func_ov004_021e3690
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_16c:
    mov r0, #0x200
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_188
    bl func_ov004_021ec958
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_188:
    mov r0, #0x200
    bl func_ov004_021ffd28
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x59]
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x100
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_1c8
    bl func_ov004_021ec9f4
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_1c8:
    mov r0, #0x100
    bl func_ov004_021ffd28
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x59]
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x40
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_20c
    mov r0, #0x1
    bl func_ov004_021eca80
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_20c:
    mov r0, #0x40
    bl func_ov004_021ffd28
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x59]
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x80
    bl func_ov004_021ffd4c
    cmp r0, #0x0
    beq .L_250
    mov r0, #0x3
    bl func_ov004_021eca80
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_250:
    mov r0, #0x80
    bl func_ov004_021ffd28
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    strneb r1, [r0, #0x59]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293bb4
_LIT1: .word data_ov004_02209a50
_LIT2: .word data_ov004_022094f0
_LIT3: .word data_ov004_02293bac
