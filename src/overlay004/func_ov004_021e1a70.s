; func_ov004_021e1a70 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e1ce0
        .extern func_ov004_021e1d34
        .global func_ov004_021e1a70
        .thumb
func_ov004_021e1a70:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x24
    str r1, [sp]
    add r1, sp, #0xc
    add r2, sp, #0x10
    bl func_ov004_021e1d34
    str r0, [sp, #0x1c]
    mov r7, #0x0
    str r7, [sp, #0x4]
    str r7, [sp, #0x8]
    cmp r0, #0x0
    bne .L_24
    add r0, r7, #0x0
    add sp, #0x24
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_24:
    ldr r1, [sp, #0xc]
    cmp r1, #0x1
    beq .L_34
    add r0, r7, #0x0
    add sp, #0x24
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_34:
    ldr r1, [sp, #0x10]
    add r6, r0, r1
    add r0, #0x8
    str r0, [sp, #0x1c]
    add r0, sp, #0x1c
    add r1, r6, #0x0
    add r2, sp, #0x14
    add r3, sp, #0x18
    bl func_ov004_021e1ce0
    cmp r0, #0x0
    beq .L_a8
    mov r4, #0xff
    ldr r5, _LIT0
.L_50:
    ldr r1, [sp, #0x14]
    cmp r1, #0x1
    beq .L_60
    cmp r1, #0x2
    beq .L_72
    cmp r1, #0x5
    beq .L_86
    b .L_98
.L_60:
    ldrh r0, [r0]
    asr r1, r0, #0x8
    and r1, r4
    lsl r0, r0, #0x8
    and r0, r5
    orr r1, r0
    lsl r0, r1, #0x10
    lsr r7, r0, #0x10
    b .L_98
.L_72:
    ldrh r0, [r0]
    asr r1, r0, #0x8
    and r1, r4
    lsl r0, r0, #0x8
    and r0, r5
    orr r1, r0
    lsl r0, r1, #0x10
    lsr r0, r0, #0x10
    str r0, [sp, #0x4]
    b .L_98
.L_86:
    ldrh r0, [r0]
    asr r1, r0, #0x8
    and r1, r4
    lsl r0, r0, #0x8
    and r0, r5
    orr r1, r0
    lsl r0, r1, #0x10
    lsr r0, r0, #0x10
    str r0, [sp, #0x8]
.L_98:
    add r0, sp, #0x1c
    add r1, r6, #0x0
    add r2, sp, #0x14
    add r3, sp, #0x18
    bl func_ov004_021e1ce0
    cmp r0, #0x0
    bne .L_50
.L_a8:
    cmp r7, #0x1
    bne .L_b2
    ldr r0, [sp, #0x4]
    cmp r0, #0x1
    beq .L_bc
.L_b2:
    mov r0, #0x0
    add sp, #0x24
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_bc:
    ldr r0, [sp, #0x8]
    cmp r0, #0x1
    blt .L_ca
    mov r1, #0x1
    ldr r0, [sp]
    str r1, [r0]
    b .L_d0
.L_ca:
    mov r1, #0x0
    ldr r0, [sp]
    str r1, [r0]
.L_d0:
    mov r0, #0x1
    add sp, #0x24
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word 0x0000ff00
