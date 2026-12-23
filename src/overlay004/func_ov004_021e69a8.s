; func_ov004_021e69a8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022092e8
        .extern data_ov004_022092f0
        .extern data_ov004_022092f4
        .extern data_ov004_02209318
        .extern data_ov004_02209320
        .extern data_ov004_02209350
        .extern data_ov004_02209a50
        .extern data_ov004_02293b20
        .extern func_ov004_021e695c
        .extern func_ov004_021f8be8
        .extern func_ov004_021ff510
        .extern func_ov004_021ffcbc
        .global func_ov004_021e69a8
        .arm
func_ov004_021e69a8:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r0, _LIT0
    bl func_ov004_021ffcbc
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
    bl func_ov004_021ff510
    mov r0, r4
    bl func_ov004_021ffcbc
    cmp r0, #0x0
    beq .L_68
    ldr r0, _LIT3
    ldr r0, [r0]
    ldrsb r0, [r0, #0x61]
    cmp r0, r7
    bne .L_1b0
    mov r0, r7
    bl func_ov004_021e695c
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
    bl func_ov004_021ff510
    mov r0, r4
    bl func_ov004_021ffcbc
    cmp r0, #0x0
    beq .L_140
    ldr r1, _LIT3
    add r0, r6, #0xa
    ldr r1, [r1]
    ldrsb r1, [r1, #0x61]
    cmp r1, r0
    bne .L_1b0
    bl func_ov004_021e695c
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
    bl func_ov004_021f8be8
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
    bl func_ov004_021ff510
    mov r0, r4
    bl func_ov004_021ffcbc
    cmp r0, #0x0
    beq .L_1a0
    ldr r1, _LIT3
    add r0, r6, #0xc
    ldr r1, [r1]
    ldrsb r1, [r1, #0x61]
    cmp r1, r0
    bne .L_1b0
    bl func_ov004_021e695c
    b .L_1b8
.L_1a0:
    add r6, r6, #0x1
    cmp r6, #0x2
    add r7, r7, #0x4
    blt .L_160
.L_1b0:
    mvn r0, #0x0
    bl func_ov004_021e695c
.L_1b8:
    ldr r0, _LIT3
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x65]
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_02209a50
_LIT1: .word data_ov004_02209350
_LIT2: .word data_ov004_022092e8
_LIT3: .word data_ov004_02293b20
_LIT4: .word data_ov004_02209318
_LIT5: .word data_ov004_022092f0
_LIT6: .word data_ov004_02209320
_LIT7: .word data_ov004_022092f4
