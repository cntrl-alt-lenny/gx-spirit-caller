; func_ov004_021df02c - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a0e4
        .extern data_ov004_0220a0e8
        .extern data_ov004_0220a0ec
        .extern data_ov004_02292334
        .extern data_ov004_0229233c
        .extern data_ov004_02292340
        .extern data_ov004_02292360
        .extern data_ov004_02292368
        .extern data_ov004_02292394
        .extern data_ov004_022923a4
        .extern data_ov004_022923a8
        .extern data_ov004_022923ac
        .extern data_ov004_02292468
        .extern data_ov004_02292528
        .extern func_02091590
        .extern func_020918f0
        .extern func_02091c3c
        .extern func_ov004_021def00
        .extern func_ov004_021df218
        .extern func_ov004_021e0da0
        .extern func_ov004_021e22dc
        .global func_ov004_021df02c
        .thumb
func_ov004_021df02c:
    push {r4, r5, lr}
    sub sp, #0xc
    add r4, r0, #0x0
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x1
    blt .L_1e
    cmp r0, #0x5
    bgt .L_1e
    mov r0, #0x9
    mvn r0, r0
    add sp, #0xc
    pop {r4, r5}
    pop {r3}
    bx r3
.L_1e:
    ldr r0, _LIT1
    str r1, [r0]
    mov r5, #0x7
    ldr r0, _LIT0
    str r5, [r0]
    ldr r0, _LIT2
    str r2, [r0]
    ldr r0, _LIT3
    str r3, [r0]
    ldr r2, [sp, #0x18]
    ldr r0, _LIT4
    str r2, [r0]
    ldr r2, [sp, #0x1c]
    ldr r0, _LIT5
    str r2, [r0]
    add r0, r1, #0x0
    bl func_ov004_021e22dc
    mov r2, #0x1
    ldr r1, _LIT6
    str r2, [r1]
    cmp r0, #0x0
    bge .L_58
    ldr r1, _LIT7
    str r0, [r1]
    add sp, #0xc
    pop {r4, r5}
    pop {r3}
    bx r3
.L_58:
    ldr r0, _LIT5
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r1, [r1]
    blx r1
    ldr r1, _LIT8
    str r0, [r1]
    cmp r0, #0x0
    bne .L_7a
    mov r0, #0x0
    mvn r0, r0
    ldr r1, _LIT7
    str r0, [r1]
    add sp, #0xc
    pop {r4, r5}
    pop {r3}
    bx r3
.L_7a:
    bl func_02091590
    cmp r0, #0x1
    beq .L_92
    mov r0, #0x8
    mvn r0, r0
    ldr r1, _LIT7
    str r0, [r1]
    add sp, #0xc
    pop {r4, r5}
    pop {r3}
    bx r3
.L_92:
    ldr r0, _LIT5
    ldr r3, [r0]
    str r3, [sp]
    str r4, [sp, #0x4]
    ldr r0, _LIT9
    ldr r1, _LIT10
    mov r2, #0x0
    ldr r4, _LIT8
    ldr r5, [r4]
    mov r4, #0x7
    bic r3, r4
    add r3, r5, r3
    bl func_02091c3c
    mov r1, #0x1
    ldr r0, _LIT0
    str r1, [r0]
    bl func_ov004_021df218
    ldr r1, _LIT11
    add r1, r0, r1
    ldr r0, _LIT12
    str r1, [r0]
    mov r0, #0x0
    ldr r1, _LIT13
    str r0, [r1]
    ldr r5, _LIT14
    add r1, r0, #0x0
    add r2, r0, #0x0
    add r3, r0, #0x0
.L_ce:
    stmia r5!, {r0, r1, r2, r3}
    stmia r5!, {r0, r1, r2, r3}
    sub r4, r4, #0x1
    cmp r4, #0x0
    bne .L_ce
    stmia r5!, {r0, r1}
    bl func_ov004_021def00
    ldr r0, _LIT9
    bl func_020918f0
    mov r0, #0x1
    ldr r1, _LIT15
    str r0, [r1]
    add sp, #0xc
    pop {r4, r5}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_02292368
_LIT1: .word data_ov004_0220a0ec
_LIT2: .word data_ov004_022923ac
_LIT3: .word data_ov004_02292334
_LIT4: .word data_ov004_0229233c
_LIT5: .word data_ov004_0220a0e4
_LIT6: .word data_ov004_022923a4
_LIT7: .word data_ov004_022923a8
_LIT8: .word data_ov004_02292360
_LIT9: .word data_ov004_02292468
_LIT10: .word func_ov004_021e0da0
_LIT11: .word 0x0000ea60
_LIT12: .word data_ov004_0220a0e8
_LIT13: .word data_ov004_02292340
_LIT14: .word data_ov004_02292528
_LIT15: .word data_ov004_02292394
