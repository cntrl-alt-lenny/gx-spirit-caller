; func_ov004_021e6794 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209088
        .extern data_ov004_02209090
        .extern data_ov004_02209094
        .extern data_ov004_022090b8
        .extern data_ov004_022090c0
        .extern data_ov004_022090f0
        .extern data_ov004_022097f0
        .extern data_ov004_022938c0
        .extern func_ov004_021e6748
        .extern func_ov004_021f8988
        .extern func_ov004_021ff2b0
        .extern func_ov004_021ffa5c
        .global func_ov004_021e6794
        .arm
func_ov004_021e6794:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r0, _LIT0
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_1b0
    ldr r6, _LIT1
    mov r7, #0x0
    ldr r5, _LIT2
    add r4, sp, #0x0
.L_28:
    mov r0, r6
    mov r1, r5
    mov r2, r4
    bl func_ov004_021ff2b0
    mov r0, r4
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_68
    ldr r0, _LIT3
    ldr r0, [r0]
    ldrsb r0, [r0, #0x61]
    cmp r0, r7
    bne .L_1b0
    mov r0, r7
    bl func_ov004_021e6748
    b .L_1b8
.L_68:
    add r7, r7, #0x1
    cmp r7, #0xa
    add r6, r6, #0x4
    blt .L_28
    ldr r7, _LIT4
    mov r6, #0x0
    ldr r5, _LIT5
    add r4, sp, #0x0
.L_88:
    mov r0, r7
    mov r1, r5
    mov r2, r4
    bl func_ov004_021ff2b0
    mov r0, r4
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_140
    ldr r1, _LIT3
    add r0, r6, #0xa
    ldr r1, [r1]
    ldrsb r1, [r1, #0x61]
    cmp r1, r0
    bne .L_1b0
    bl func_ov004_021e6748
    cmp r6, #0x0
    bne .L_1b8
    ldr r0, _LIT3
    ldr r2, [r0]
    ldrb r1, [r2, #0x65]
    add r1, r1, #0x1
    strb r1, [r2, #0x65]
    ldr r2, [r0]
    ldrb r1, [r2, #0x65]
    cmp r1, #0x28
    addcc sp, sp, #0xc
    ldmccia sp!, {r4, r5, r6, r7, pc}
    ldrb r1, [r2, #0x66]
    cmp r1, #0x0
    bne .L_120
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT3
    mvn r1, #0x0
    ldr r0, [r0]
    add sp, sp, #0xc
    strb r1, [r0, #0x61]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_120:
    mov r1, #0x10
    strb r1, [r2, #0x60]
    ldr r1, [r0]
    add sp, sp, #0xc
    ldrb r0, [r1, #0x65]
    sub r0, r0, #0x7
    strb r0, [r1, #0x65]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_140:
    add r6, r6, #0x1
    cmp r6, #0x2
    add r7, r7, #0x4
    blt .L_88
    ldr r7, _LIT6
    mov r6, #0x0
    ldr r5, _LIT7
    add r4, sp, #0x0
.L_160:
    mov r0, r7
    mov r1, r5
    mov r2, r4
    bl func_ov004_021ff2b0
    mov r0, r4
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_1a0
    ldr r1, _LIT3
    add r0, r6, #0xc
    ldr r1, [r1]
    ldrsb r1, [r1, #0x61]
    cmp r1, r0
    bne .L_1b0
    bl func_ov004_021e6748
    b .L_1b8
.L_1a0:
    add r6, r6, #0x1
    cmp r6, #0x2
    add r7, r7, #0x4
    blt .L_160
.L_1b0:
    mvn r0, #0x0
    bl func_ov004_021e6748
.L_1b8:
    ldr r0, _LIT3
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x65]
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022097f0
_LIT1: .word data_ov004_022090f0
_LIT2: .word data_ov004_02209088
_LIT3: .word data_ov004_022938c0
_LIT4: .word data_ov004_022090b8
_LIT5: .word data_ov004_02209090
_LIT6: .word data_ov004_022090c0
_LIT7: .word data_ov004_02209094
