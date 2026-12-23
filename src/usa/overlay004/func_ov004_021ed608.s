; func_ov004_021ed608 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209290
        .extern data_ov004_022097f0
        .extern data_ov004_0229394c
        .extern data_ov004_02293954
        .extern func_ov004_021e347c
        .extern func_ov004_021ec6f8
        .extern func_ov004_021ec794
        .extern func_ov004_021ec820
        .extern func_ov004_021ec984
        .extern func_ov004_021f7650
        .extern func_ov004_021f8988
        .extern func_ov004_021ff918
        .extern func_ov004_021ff9f0
        .extern func_ov004_021ffac8
        .extern func_ov004_021ffaec
        .extern func_ov004_021ffb10
        .global func_ov004_021ed608
        .arm
func_ov004_021ed608:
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
    bl func_ov004_021ff9f0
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
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_98
    cmp r5, #0x4
    ldrlt r0, _LIT0
    ldrlt r0, [r0]
    strltb r5, [r0, #0x50]
    blt .L_a8
    mov r0, #0x1
    bl func_ov004_021e347c
    ldr r0, _LIT3
    strb r5, [r0]
    bl func_ov004_021ec984
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_98:
    add r5, r5, #0x1
    cmp r5, #0x5
    add r4, r4, #0x8
    bcc .L_58
.L_a8:
    ldr r0, _LIT1
    bl func_ov004_021ff918
    cmp r0, #0x0
    beq .L_128
    ldr r5, _LIT2
    mov r4, #0x0
.L_c0:
    mov r0, r5
    bl func_ov004_021ff918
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
    bl func_ov004_021f8988
    b .L_128
.L_fc:
    mov r0, #0x1
    bl func_ov004_021e347c
    ldr r0, _LIT3
    strb r4, [r0]
    bl func_ov004_021ec984
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_118:
    add r4, r4, #0x1
    cmp r4, #0x4
    add r5, r5, #0x8
    blt .L_c0
.L_128:
    mov r0, #0x1
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_14c
    mov r0, #0x1
    bl func_ov004_021e347c
    bl func_ov004_021f7650
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_14c:
    mov r0, #0x2
    bl func_ov004_021ffb10
    cmp r0, #0x0
    beq .L_16c
    mov r0, #0x0
    bl func_ov004_021e347c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_16c:
    mov r0, #0x200
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_188
    bl func_ov004_021ec6f8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_188:
    mov r0, #0x200
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x59]
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x100
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_1c8
    bl func_ov004_021ec794
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_1c8:
    mov r0, #0x100
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x59]
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x40
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_20c
    mov r0, #0x1
    bl func_ov004_021ec820
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_20c:
    mov r0, #0x40
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    addne sp, sp, #0x4
    strneb r1, [r0, #0x59]
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x80
    bl func_ov004_021ffaec
    cmp r0, #0x0
    beq .L_250
    mov r0, #0x3
    bl func_ov004_021ec820
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_250:
    mov r0, #0x80
    bl func_ov004_021ffac8
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    ldrne r0, [r0]
    strneb r1, [r0, #0x59]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293954
_LIT1: .word data_ov004_022097f0
_LIT2: .word data_ov004_02209290
_LIT3: .word data_ov004_0229394c
