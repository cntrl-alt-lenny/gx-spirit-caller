; func_ov004_021e1758 - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220a0dc
        .extern data_ov004_0220a0f8
        .extern data_ov004_02292380
        .extern data_ov004_022923b4
        .extern data_ov004_02292864
        .extern func_ov004_021e1968
        .extern func_ov004_021e19d0
        .global func_ov004_021e1758
        .thumb
func_ov004_021e1758:
    push {r4, lr}
    sub sp, #0x10
    add r4, r0, #0x0
    ldr r1, _LIT0
    add r0, sp, #0x4
    strh r1, [r0]
    ldr r3, _LIT1
    add r2, sp, #0x4
    add r2, #0x2
    mov r1, #0x7
.L_14:
    ldrb r0, [r3]
    add r3, r3, #0x1
    strb r0, [r2]
    add r2, r2, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_14
    ldr r0, _LIT2
    ldr r0, [r0]
    mov r1, #0x1
    add r2, sp, #0x4
    mov r3, #0x2
    bl func_ov004_021e1968
    mov r1, #0x2
    add r2, sp, #0x4
    add r3, r1, #0x0
    bl func_ov004_021e1968
    ldr r1, _LIT3
    ldr r1, [r1]
    cmp r1, #0x0
    beq .L_4c
    mov r1, #0x5
    add r2, sp, #0x4
    mov r3, #0x2
    bl func_ov004_021e1968
.L_4c:
    mov r1, #0x3
    add r2, sp, #0x4
    add r2, #0x2
    mov r3, #0x7
    bl func_ov004_021e1968
    add r3, r0, #0x0
    ldr r1, _LIT3
    ldr r1, [r1]
    cmp r1, #0x0
    beq .L_6e
    mov r1, #0x4
    ldr r2, _LIT4
    mov r3, #0x6
    bl func_ov004_021e1968
    add r3, r0, #0x0
.L_6e:
    mov r0, #0x0
    str r0, [sp]
    add r0, r4, #0x0
    mov r1, #0x2
    ldr r2, _LIT5
    ldr r4, _LIT2
    ldr r4, [r4]
    sub r3, r3, r4
    add r3, #0x8
    bl func_ov004_021e19d0
    add sp, #0x10
    pop {r4}
    pop {r3}
    bx r3
_LIT0: .word 0x00000100
_LIT1: .word data_ov004_0220a0f8
_LIT2: .word data_ov004_0220a0dc
_LIT3: .word data_ov004_02292380
_LIT4: .word data_ov004_022923b4
_LIT5: .word data_ov004_02292864
