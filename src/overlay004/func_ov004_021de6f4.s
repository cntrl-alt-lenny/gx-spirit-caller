; func_ov004_021de6f4 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022923d0
        .extern data_ov004_022923d8
        .extern data_ov004_022923dc
        .extern data_ov004_022923e0
        .extern data_ov004_022923f0
        .extern func_020924c0
        .extern func_02092614
        .extern func_ov004_021de7f8
        .extern func_ov004_021de8f0
        .global func_ov004_021de6f4
        .thumb
func_ov004_021de6f4:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r5, r0, #0x0
    add r6, r1, #0x0
    mov r4, #0x1
    ldr r0, _LIT0
    ldr r1, _LIT1
    mov r2, #0x4
    bl func_02092614
    cmp r5, #0x0
    beq .L_1c
    cmp r6, #0x0
    bne .L_28
.L_1c:
    mov r0, #0x0
    mvn r0, r0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_28:
    bl OS_DisableIrq
    ldr r1, _LIT2
    str r5, [r1]
    ldr r1, _LIT3
    str r6, [r1]
    bl OS_RestoreIrq
    ldr r0, _LIT4
    ldr r1, _LIT2
    ldr r1, [r1]
    blx r1
    add r1, r0, #0x0
    ldr r0, _LIT5
    str r1, [r0]
    cmp r1, #0x0
    bne .L_56
    mov r0, #0x0
    mvn r0, r0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_56:
    ldr r0, _LIT6
    ldr r2, _LIT4
    bl func_ov004_021de8f0
    cmp r0, #0x0
    bne .L_64
    mov r4, #0x0
.L_64:
    cmp r4, #0x0
    beq .L_bc
    ldr r5, _LIT0
    add r6, sp, #0x0
    mov r7, #0x1
.L_6e:
    add r0, r5, #0x0
    add r1, r6, #0x0
    add r2, r7, #0x0
    bl func_020924c0
    ldr r0, [sp]
    cmp r0, #0xf
    bhi .L_b6
    add r0, r0, r0
    add r0, pc
    ldrh r0, [r0, #0x8]
    lsl r0, r0, #0x10
    asr r0, r0, #0x10
    add r0, pc
    bx r0
.L_8c:
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b8 - .L_8c + 1
    .short .L_b8 - .L_8c + 1
    .short .L_ac - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
    .short .L_b6 - .L_8c + 1
.L_ac:
    mov r0, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_b6:
    mov r4, #0x0
.L_b8:
    cmp r4, #0x0
    bne .L_6e
.L_bc:
    ldr r0, _LIT5
    ldr r0, [r0]
    ldr r1, _LIT3
    ldr r1, [r1]
    blx r1
    mov r0, #0x0
    mvn r0, r0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_022923f0
_LIT1: .word data_ov004_022923e0
_LIT2: .word data_ov004_022923d0
_LIT3: .word data_ov004_022923dc
_LIT4: .word 0x00005890
_LIT5: .word data_ov004_022923d8
_LIT6: .word func_ov004_021de7f8
