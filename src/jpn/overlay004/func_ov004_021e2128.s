; func_ov004_021e2128 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a0e8
        .extern data_ov004_0220a14c
        .extern data_ov004_02292340
        .extern data_ov004_02292348
        .extern data_ov004_02292350
        .extern data_ov004_02292354
        .extern data_ov004_0229238c
        .extern func_0206e748
        .extern func_02091680
        .extern func_0209336c
        .extern func_020933bc
        .extern func_02093524
        .extern func_ov004_021df218
        .extern func_ov004_021e23a4
        .extern func_ov004_021e23ec
        .extern func_ov004_021e25cc
        .global func_ov004_021e2128
        .thumb
func_ov004_021e2128:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x34
    mov r5, #0x1
    mvn r6, r5
    ldr r0, _LIT0
    ldr r2, [r0]
    ldr r0, _LIT1
    ldr r1, [r0]
    mov r0, #0xc0
    mul r1, r0
    add r7, r2, r1
    cmp r7, #0x0
    bne .L_24
    mov r0, #0x0
    add sp, #0x34
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_24:
    add r0, r7, #0x0
    mov r1, #0x0
    ldr r2, _LIT2
    bl func_ov004_021e25cc
    cmp r0, #0x0
    bne .L_3e
    lsl r0, r5, #0x0
    mvn r0, r0
    add sp, #0x34
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_3e:
    add r0, sp, #0x8
    bl func_02093524
    mov r0, #0x12
    str r0, [sp]
    add r0, sp, #0x8
    ldr r1, _LIT3
    mov r2, #0x0
    ldr r3, _LIT4
    bl func_0209336c
    mov r4, #0x0
    mov r0, #0x7
    mvn r0, r0
    str r0, [sp, #0x4]
.L_5c:
    bl func_ov004_021df218
    ldr r1, _LIT5
    ldr r1, [r1]
    cmp r0, r1
    bcc .L_6e
    mov r0, #0x2
    mvn r6, r0
    b .L_f4
.L_6e:
    ldr r0, _LIT6
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_7c
    mov r0, #0x7
    mvn r6, r0
    b .L_f4
.L_7c:
    mov r0, #0xa
    bl func_02091680
    bl func_ov004_021e23ec
    cmp r0, #0x0
    beq .L_f0
.L_8a:
    cmp r0, #0xc
    bgt .L_a4
    cmp r0, #0xc
    bge .L_ba
    cmp r0, #0x5
    bgt .L_e6
    cmp r0, #0x4
    blt .L_e6
    cmp r0, #0x4
    beq .L_e8
    cmp r0, #0x5
    beq .L_e8
    b .L_e6
.L_a4:
    cmp r0, #0x13
    bgt .L_e6
    cmp r0, #0xd
    blt .L_e6
    cmp r0, #0xd
    beq .L_c0
    cmp r0, #0x12
    beq .L_e8
    cmp r0, #0x13
    beq .L_e8
    b .L_e6
.L_ba:
    add r5, r4, #0x0
    mov r6, #0x1
    b .L_e8
.L_c0:
    ldr r0, _LIT6
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_ce
    add r5, r4, #0x0
    ldr r6, [sp, #0x4]
    b .L_e8
.L_ce:
    add r0, r7, #0x0
    add r1, r4, #0x0
    ldr r2, _LIT2
    bl func_ov004_021e25cc
    cmp r0, #0x0
    bne .L_e8
    add r0, r6, #0x0
    add sp, #0x34
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_e6:
    add r5, r4, #0x0
.L_e8:
    bl func_ov004_021e23ec
    cmp r0, #0x0
    bne .L_8a
.L_f0:
    cmp r5, #0x0
    bne .L_5c
.L_f4:
    add r0, sp, #0x8
    bl func_020933bc
.L_fa:
    bl func_ov004_021e23ec
    cmp r0, #0x0
    bne .L_fa
    cmp r6, #0x0
    ble .L_122
    mov r1, #0x1
    ldr r0, _LIT7
    str r1, [r0]
    ldr r0, _LIT8
    bl func_0206e748
    cmp r0, #0x0
    bge .L_11c
    mov r0, #0x1
    mvn r6, r0
    b .L_122
.L_11c:
    mov r1, #0x1
    ldr r0, _LIT9
    str r1, [r0]
.L_122:
    add r0, r6, #0x0
    add sp, #0x34
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_0229238c
_LIT1: .word data_ov004_02292348
_LIT2: .word 0x00030000
_LIT3: .word 0x003fec42
_LIT4: .word func_ov004_021e23a4
_LIT5: .word data_ov004_0220a0e8
_LIT6: .word data_ov004_02292340
_LIT7: .word data_ov004_02292350
_LIT8: .word data_ov004_0220a14c
_LIT9: .word data_ov004_02292354
