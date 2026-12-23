; func_ov004_021e53ec - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208dbc
        .extern data_ov004_02208dc0
        .extern data_ov004_02208de4
        .extern data_ov004_02208dec
        .extern data_ov004_02208dfc
        .extern data_ov004_02208e0c
        .extern data_ov004_022097f0
        .extern data_ov004_0220a40c
        .extern data_ov004_022938bc
        .extern func_ov004_021f8988
        .extern func_ov004_021ff2b0
        .extern func_ov004_021ff9f0
        .global func_ov004_021e53ec
        .arm
func_ov004_021e53ec:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0xc
    ldr r0, _LIT0
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    addeq sp, sp, #0xc
    ldmeqia sp!, {r4, r5, r6, r7, pc}
    ldr r0, _LIT1
    mvn r1, #0x0
    ldr r0, [r0]
    ldr r7, _LIT2
    strb r1, [r0, #0x11e]
    mov r4, #0x0
    ldr r6, _LIT3
    add r5, sp, #0x0
.L_3c:
    mov r0, r7
    mov r1, r6
    mov r2, r5
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_9c
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x124]
    cmp r0, #0x0
    bne .L_80
    mov r0, #0x9
    bl func_ov004_021f8988
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_80:
    mov r0, #0x0
    bl func_ov004_021f8988
    ldr r0, _LIT1
    add sp, sp, #0xc
    ldr r0, [r0]
    strb r4, [r0, #0x11e]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_9c:
    add r4, r4, #0x1
    cmp r4, #0x2f
    add r7, r7, #0x4
    blt .L_3c
    ldr r7, _LIT4
    ldr r6, _LIT5
    mov r4, #0x0
    add r5, sp, #0x0
.L_bc:
    mov r0, r6
    mov r1, r7
    mov r2, r5
    bl func_ov004_021ff2b0
    mov r0, r5
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_148
    cmp r4, #0x3
    bne .L_f8
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x123]
    cmp r0, #0x0
    beq .L_114
.L_f8:
    cmp r4, #0x2
    bne .L_124
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x124]
    cmp r0, #0x0
    bne .L_124
.L_114:
    mov r0, #0x9
    bl func_ov004_021f8988
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_124:
    ldr r0, _LIT6
    ldr r0, [r0, r4, lsl #0x2]
    bl func_ov004_021f8988
    ldr r0, _LIT1
    add r1, r4, #0x2f
    ldr r0, [r0]
    add sp, sp, #0xc
    strb r1, [r0, #0x11e]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_148:
    add r4, r4, #0x1
    cmp r4, #0x4
    add r7, r7, #0x4
    add r6, r6, #0x4
    blt .L_bc
    ldr r7, _LIT7
    mov r6, #0x0
    ldr r5, _LIT8
    add r4, sp, #0x0
.L_16c:
    mov r0, r7
    mov r1, r5
    mov r2, r4
    bl func_ov004_021ff2b0
    mov r0, r4
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_1ac
    mov r0, #0x0
    bl func_ov004_021f8988
    ldr r0, _LIT1
    add r1, r6, #0x33
    ldr r0, [r0]
    add sp, sp, #0xc
    strb r1, [r0, #0x11e]
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_1ac:
    add r6, r6, #0x1
    cmp r6, #0x2
    add r7, r7, #0x4
    blt .L_16c
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_022097f0
_LIT1: .word data_ov004_022938bc
_LIT2: .word data_ov004_02208e0c
_LIT3: .word data_ov004_02208dc0
_LIT4: .word data_ov004_02208dfc
_LIT5: .word data_ov004_02208dec
_LIT6: .word data_ov004_0220a40c
_LIT7: .word data_ov004_02208de4
_LIT8: .word data_ov004_02208dbc
