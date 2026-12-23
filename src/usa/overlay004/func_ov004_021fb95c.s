; func_ov004_021fb95c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220b0f4
        .extern data_ov004_0220b10c
        .extern data_ov004_0220b124
        .extern data_ov004_02293a04
        .extern data_ov004_02293a08
        .extern func_02093b08
        .extern func_0209e2b8
        .extern func_ov004_021fc960
        .extern func_ov004_021fc9d0
        .global func_ov004_021fb95c
        .arm
func_ov004_021fb95c:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r3, _LIT0
    mov r6, r0
    ldr r0, [r3]
    mov r5, r1
    ldr r0, [r0, #0x40]
    mov r4, r2
    cmp r0, #0x1
    beq .L_28
    bl func_02093b08
.L_28:
    ldr r2, _LIT0
    mov r1, #0x180
    ldr r0, [r2]
    mov r3, #0xe0
    add r0, r0, #0x1000
    str r1, [r0, #0x2a4]
    ldr r0, [r2]
    ldr r1, _LIT1
    add r0, r0, #0x1000
    str r3, [r0, #0x2a0]
    ldr r3, [r1]
    cmp r3, #0x0
    beq .L_74
    ldr r0, [r2]
    ldr r1, _LIT2
    add r0, r0, #0x1000
    ldr r2, [r0, #0x2a4]
    mov r0, #0x8000000
    blx r3
.L_74:
    ldr r0, _LIT1
    ldr r3, [r0]
    cmp r3, #0x0
    beq .L_a0
    ldr r0, _LIT0
    ldr r1, _LIT3
    ldr r2, [r0]
    mov r0, #0x8000000
    add r2, r2, #0x1000
    ldr r2, [r2, #0x2a0]
    blx r3
.L_a0:
    ldr r1, _LIT0
    mov r0, #0x3
    ldr r1, [r1]
    str r6, [r1, #0x44]
    bl func_ov004_021fc9d0
    ldr r0, _LIT0
    ldr r1, [r0]
    strh r5, [r1, #0xc]
    ldr r0, [r0]
    strh r4, [r0, #0x32]
    bl func_0209e2b8
    ldr r1, _LIT0
    mov r2, #0xd0
    ldr r3, [r1]
    mov r4, #0x44
    strh r0, [r3, #0x18]
    ldr r0, [r1]
    mov r3, #0x2
    strh r2, [r0, #0x34]
    ldr r0, [r1]
    mov r2, #0x0
    strh r4, [r0, #0x36]
    ldr r0, [r1]
    mov r4, #0x1
    strh r3, [r0, #0x10]
    ldr r0, [r1]
    cmp r6, #0x2
    strh r2, [r0, #0x16]
    ldr r0, [r1]
    strh r2, [r0, #0x12]
    ldr r0, [r1]
    strh r4, [r0, #0xe]
    ldr r0, _LIT0
    movne r4, r2
    ldr r0, [r0]
    cmp r6, #0x0
    strh r4, [r0, #0x14]
    beq .L_148
    cmp r6, #0x2
    beq .L_148
    cmp r6, #0x4
    bne .L_150
.L_148:
    bl func_ov004_021fc960
    ldmia sp!, {r4, r5, r6, pc}
.L_150:
    ldr r0, _LIT1
    ldr r3, [r0]
    cmp r3, #0x0
    beq .L_170
    ldr r1, _LIT4
    mov r2, r6
    mov r0, #0x8000000
    blx r3
.L_170:
    mov r0, #0x0
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293a08
_LIT1: .word data_ov004_02293a04
_LIT2: .word data_ov004_0220b0f4
_LIT3: .word data_ov004_0220b10c
_LIT4: .word data_ov004_0220b124
