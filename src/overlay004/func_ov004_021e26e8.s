; func_ov004_021e26e8 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_02292598
        .extern data_ov004_022925b8
        .extern data_ov004_022925bc
        .extern data_ov004_022925cc
        .extern data_ov004_022925dc
        .extern data_ov004_02292610
        .extern func_0207bfd4
        .extern func_0207c280
        .extern func_ov004_021e2b14
        .global func_ov004_021e26e8
        .thumb
func_ov004_021e26e8:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r6, r0, #0x0
    add r5, r1, #0x0
    add r7, r2, #0x0
    bl OS_DisableIrq
    add r4, r0, #0x0
    ldr r0, _LIT0
    str r5, [r0]
    add r2, r5, #0x0
    add r2, #0x63
    mov r0, #0x3
    bic r2, r0
    ldr r0, _LIT1
    str r2, [r0]
    add r1, r2, #0x0
    add r1, #0x2f
    mov r3, #0x1f
    bic r1, r3
    ldr r3, _LIT2
    str r1, [r3]
    ldr r3, _LIT3
    add r1, r1, r3
    mov r3, #0x1f
    bic r1, r3
    ldr r3, _LIT4
    str r1, [r3]
    add r1, #0xdf
    mov r3, #0x1f
    bic r1, r3
    str r1, [r2, #0x4]
    ldr r1, [r0]
    add r3, r5, r7
    ldr r2, [r1, #0x4]
    sub r2, r3, r2
    str r2, [r1, #0x8]
    mov r2, #0x0
    ldr r1, [r0]
    str r2, [r1, #0xc]
    ldr r1, [r0]
    mov r0, #0x3
    str r0, [r1]
    ldr r0, _LIT5
    str r6, [r0]
    ldr r0, _LIT6
    ldr r0, [r0]
    cmp r0, #0x0
    bne .L_86
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT7
    bl func_0207c280
    cmp r0, #0x0
    beq .L_80
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_80:
    mov r1, #0x1
    ldr r0, _LIT6
    str r1, [r0]
.L_86:
    ldr r0, _LIT6
    ldr r0, [r0]
    cmp r0, #0x1
    bne .L_c2
    ldr r0, _LIT1
    ldr r0, [r0]
    ldr r1, _LIT8
    bl func_0207bfd4
    cmp r0, #0x3
    beq .L_ac
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_ac:
    mov r1, #0x4
    ldr r0, _LIT6
    str r1, [r0]
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_c2:
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_022925b8
_LIT1: .word data_ov004_02292598
_LIT2: .word data_ov004_022925cc
_LIT3: .word 0x0000231f
_LIT4: .word data_ov004_022925dc
_LIT5: .word data_ov004_02292610
_LIT6: .word data_ov004_022925bc
_LIT7: .word 0x00002300
_LIT8: .word func_ov004_021e2b14
