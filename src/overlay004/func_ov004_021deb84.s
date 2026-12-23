; func_ov004_021deb84 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_020bee7c
        .extern data_020bee84
        .extern data_ov004_02292544
        .extern data_ov004_02292550
        .extern data_ov004_02292554
        .extern data_ov004_02292558
        .extern data_ov004_02292568
        .extern data_ov004_02292570
        .extern func_0207be90
        .extern func_020945f4
        .extern func_ov004_021dece4
        .global func_ov004_021deb84
        .thumb
func_ov004_021deb84:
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
    cmp r5, #0x0
    beq .L_36
    mov r2, #0x0
    ldr r1, _LIT1
.L_20:
    ldrb r0, [r5]
    add r5, r5, #0x1
    strb r0, [r1]
    add r1, r1, #0x1
    add r2, r2, #0x1
    cmp r2, #0x6
    blt .L_20
    ldr r1, _LIT1
    ldr r0, _LIT2
    str r1, [r0]
    b .L_46
.L_36:
    ldr r0, _LIT1
    mov r1, #0xff
    mov r2, #0x6
    bl func_020945f4
    ldr r1, _LIT3
    ldr r0, _LIT2
    str r1, [r0]
.L_46:
    cmp r4, #0x0
    beq .L_84
    cmp r6, #0x0
    ble .L_84
    cmp r6, #0x20
    bgt .L_84
    mov r1, #0x0
    cmp r6, #0x0
    ble .L_68
    ldr r2, _LIT4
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
    bge .L_7c
    ldr r0, _LIT4
    add r2, r0, r1
    mov r0, #0x0
.L_72:
    strb r0, [r2]
    add r2, r2, #0x1
    add r1, r1, #0x1
    cmp r1, #0x20
    blt .L_72
.L_7c:
    ldr r1, _LIT4
    ldr r0, _LIT5
    str r1, [r0]
    b .L_94
.L_84:
    ldr r0, _LIT4
    mov r1, #0xff
    mov r2, #0x20
    bl func_020945f4
    ldr r1, _LIT6
    ldr r0, _LIT5
    str r1, [r0]
.L_94:
    ldr r0, _LIT7
    ldr r0, [r0]
    cmp r0, #0x3
    bne .L_c6
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT5
    ldr r1, [r1]
    ldr r2, _LIT0
    ldr r2, [r2]
    bl func_0207be90
    cmp r0, #0x3
    bne .L_e4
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
.L_c6:
    bl func_ov004_021dece4
    cmp r0, #0x1
    bne .L_e4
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
.L_e4:
    add r0, r7, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word data_ov004_02292544
_LIT1: .word data_ov004_02292568
_LIT2: .word data_ov004_02292550
_LIT3: .word data_020bee7c
_LIT4: .word data_ov004_02292570
_LIT5: .word data_ov004_02292554
_LIT6: .word data_020bee84
_LIT7: .word data_ov004_02292558
