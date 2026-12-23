; func_ov004_021e27e0 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern Copy32
        .extern OS_DisableIrq
        .extern OS_RestoreIrq
        .extern data_ov004_022925b8
        .extern data_ov004_022925bc
        .extern data_ov004_022925dc
        .extern data_ov004_022925e8
        .extern func_0207b9c0
        .extern func_020945f4
        .extern func_02094688
        .extern func_ov004_021e2a90
        .global func_ov004_021e27e0
        .thumb
func_ov004_021e27e0:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r7, r0, #0x0
    add r5, r1, #0x0
    add r6, r2, #0x0
    bl OS_DisableIrq
    add r4, r0, #0x0
    ldr r0, _LIT0
    str r6, [r0]
    cmp r5, #0x0
    beq .L_26
    add r0, r5, #0x0
    ldr r1, _LIT1
    ldr r1, [r1]
    mov r2, #0x60
    bl func_02094688
    b .L_32
.L_26:
    ldr r0, _LIT1
    ldr r0, [r0]
    mov r1, #0x0
    mov r2, #0x60
    bl func_020945f4
.L_32:
    add r0, r7, #0x0
    ldr r1, _LIT2
    ldr r1, [r1]
    mov r2, #0xc0
    bl Copy32
    bl func_ov004_021e2a90
    cmp r0, #0x1
    bne .L_5c
    mov r1, #0x8
    ldr r0, _LIT3
    str r1, [r0]
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_5c:
    ldr r0, _LIT3
    ldr r0, [r0]
    cmp r0, #0x3
    bne .L_8e
    ldr r0, _LIT2
    ldr r0, [r0]
    ldr r1, _LIT1
    ldr r1, [r1]
    ldr r2, _LIT0
    ldr r2, [r2]
    bl func_0207b9c0
    cmp r0, #0x3
    bne .L_8e
    mov r1, #0x8
    ldr r0, _LIT3
    str r1, [r0]
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x1
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_8e:
    add r0, r4, #0x0
    bl OS_RestoreIrq
    mov r0, #0x0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_022925e8
_LIT1: .word data_ov004_022925b8
_LIT2: .word data_ov004_022925dc
_LIT3: .word data_ov004_022925bc
