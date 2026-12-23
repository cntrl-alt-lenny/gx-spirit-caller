; func_ov004_021e2724 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_020bed88
        .extern data_020bed90
        .extern data_ov004_0229235c
        .extern data_ov004_02292374
        .extern data_ov004_02292378
        .extern data_ov004_02292390
        .extern data_ov004_022923c4
        .extern data_ov004_02292424
        .extern func_0207bda8
        .extern func_02094500
        .extern func_ov004_021e287c
        .global func_ov004_021e2724
        .thumb
func_ov004_021e2724:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r5, r0, #0x0
    add r4, r1, #0x0
    add r6, r2, #0x0
    str r3, [sp]
    bl OS_DisableIrq
    add r7, r0, #0x0
    ldr r1, _LIT0
    ldr r0, [sp]
    str r0, [r1]
    ldr r0, _LIT1
    ldr r1, _LIT2
    str r0, [r1]
    cmp r5, #0x0
    beq .L_34
    mov r2, #0x0
.L_24:
    ldrb r1, [r5]
    add r5, r5, #0x1
    strb r1, [r0]
    add r0, r0, #0x1
    add r2, r2, #0x1
    cmp r2, #0x6
    blt .L_24
    b .L_42
.L_34:
    mov r1, #0xff
    mov r2, #0x6
    bl func_02094500
    ldr r1, _LIT3
    ldr r0, _LIT2
    str r1, [r0]
.L_42:
    ldr r2, _LIT4
    ldr r0, _LIT5
    str r2, [r0]
    cmp r4, #0x0
    beq .L_7e
    cmp r6, #0x0
    ble .L_7e
    cmp r6, #0x20
    bge .L_7e
    mov r1, #0x0
    cmp r6, #0x0
    ble .L_68
.L_5a:
    ldrb r0, [r4]
    add r4, r4, #0x1
    strb r0, [r2]
    add r2, r2, #0x1
    add r1, r1, #0x1
    cmp r1, r6
    blt .L_5a
.L_68:
    cmp r1, #0x20
    bge .L_8e
    ldr r0, _LIT4
    add r2, r0, r1
    mov r0, #0x0
.L_72:
    strb r0, [r2]
    add r2, r2, #0x1
    add r1, r1, #0x1
    cmp r1, #0x20
    blt .L_72
    b .L_8e
.L_7e:
    ldr r0, _LIT4
    mov r1, #0xff
    mov r2, #0x20
    bl func_02094500
    ldr r1, _LIT6
    ldr r0, _LIT5
    str r1, [r0]
.L_8e:
    ldr r0, _LIT7
    ldr r0, [r0]
    cmp r0, #0x3
    bne .L_be
    ldr r0, _LIT1
    ldr r1, _LIT5
    ldr r1, [r1]
    ldr r2, _LIT0
    ldr r2, [r2]
    bl func_0207bda8
    cmp r0, #0x3
    bne .L_dc
    mov r1, #0x6
    ldr r0, _LIT7
    str r1, [r0]
    add r0, r7, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_be:
    bl func_ov004_021e287c
    cmp r0, #0x1
    bne .L_dc
    mov r1, #0x6
    ldr r0, _LIT7
    str r1, [r0]
    add r0, r7, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_dc:
    add r0, r7, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292390
_LIT1: .word data_ov004_022923c4
_LIT2: .word data_ov004_02292374
_LIT3: .word data_020bed88
_LIT4: .word data_ov004_02292424
_LIT5: .word data_ov004_02292378
_LIT6: .word data_020bed90
_LIT7: .word data_ov004_0229235c
