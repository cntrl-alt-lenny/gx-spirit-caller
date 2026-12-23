; func_ov004_021e4e90 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208dbc
        .extern data_ov004_02208dc0
        .extern data_ov004_02208de4
        .extern data_ov004_02208df4
        .extern data_ov004_02208e04
        .extern data_ov004_02208e0c
        .extern data_ov004_022097f0
        .extern data_ov004_022938bc
        .extern func_ov004_021e4e3c
        .extern func_ov004_021f8988
        .extern func_ov004_021ff2b0
        .extern func_ov004_021ffa5c
        .global func_ov004_021e4e90
        .arm
func_ov004_021e4e90:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r0, _LIT0
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_1c4
    ldr r7, _LIT1
    mov r4, #0x0
    ldr r6, _LIT2
    add r5, sp, #0x0
.L_28:
    mov r0, r7
    mov r1, r6
    mov r2, r5
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_6c
    ldr r0, _LIT3
    ldr r0, [r0]
    add r0, r0, #0x100
    ldrsb r0, [r0, #0x1e]
    cmp r0, r4
    bne .L_1c4
    mov r0, r4
    bl func_ov004_021e4e3c
    b .L_1cc
.L_6c:
    add r4, r4, #0x1
    cmp r4, #0x2f
    add r7, r7, #0x4
    blt .L_28
    ldr r7, _LIT4
    ldr r6, _LIT5
    mov r5, #0x2
    add r4, sp, #0x0
.L_8c:
    mov r0, r6
    mov r1, r7
    mov r2, r4
    bl func_ov004_021ff2b0
    mov r0, r4
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_14c
    ldr r1, _LIT3
    add r0, r5, #0x2f
    ldr r1, [r1]
    add r1, r1, #0x100
    ldrsb r1, [r1, #0x1e]
    cmp r1, r0
    bne .L_1c4
    bl func_ov004_021e4e3c
    cmp r5, #0x3
    addne sp, sp, #0xc
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldr r0, _LIT3
    ldr r2, [r0]
    ldrb r1, [r2, #0x122]
    add r1, r1, #0x1
    strb r1, [r2, #0x122]
    ldr r2, [r0]
    ldrb r1, [r2, #0x122]
    cmp r1, #0x28
    addcc sp, sp, #0xc
    ldmccia sp!, {r4, r5, r6, r7, pc}
    ldrb r1, [r2, #0x123]
    cmp r1, #0x0
    bne .L_12c
    mov r0, #0x9
    bl func_ov004_021f8988
    ldr r0, _LIT3
    mvn r1, #0x0
    ldr r0, [r0]
    add sp, sp, #0xc
    strb r1, [r0, #0x11e]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_12c:
    mov r1, #0x80
    strb r1, [r2, #0x11c]
    ldr r1, [r0]
    add sp, sp, #0xc
    ldrb r0, [r1, #0x122]
    sub r0, r0, #0x7
    strb r0, [r1, #0x122]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_14c:
    add r5, r5, #0x1
    cmp r5, #0x4
    add r7, r7, #0x4
    add r6, r6, #0x4
    blt .L_8c
    ldr r7, _LIT6
    mov r6, #0x0
    ldr r5, _LIT7
    add r4, sp, #0x0
.L_170:
    mov r0, r7
    mov r1, r5
    mov r2, r4
    bl func_ov004_021ff2b0
    mov r0, r4
    bl func_ov004_021ffa5c
    cmp r0, #0x0
    beq .L_1b4
    ldr r1, _LIT3
    add r0, r6, #0x33
    ldr r1, [r1]
    add r1, r1, #0x100
    ldrsb r1, [r1, #0x1e]
    cmp r1, r0
    bne .L_1c4
    bl func_ov004_021e4e3c
    b .L_1cc
.L_1b4:
    add r6, r6, #0x1
    cmp r6, #0x2
    add r7, r7, #0x4
    blt .L_170
.L_1c4:
    mvn r0, #0x0
    bl func_ov004_021e4e3c
.L_1cc:
    ldr r0, _LIT3
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x122]
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022097f0
_LIT1: .word data_ov004_02208e0c
_LIT2: .word data_ov004_02208dc0
_LIT3: .word data_ov004_022938bc
_LIT4: .word data_ov004_02208e04
_LIT5: .word data_ov004_02208df4
_LIT6: .word data_ov004_02208de4
_LIT7: .word data_ov004_02208dbc
