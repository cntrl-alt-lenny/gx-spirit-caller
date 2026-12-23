; func_ov004_021e0bb4 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_020a7368
        .extern func_020a7440
        .extern func_020b3850
        .extern func_ov004_021dfe74
        .extern func_ov004_021e06bc
        .extern func_ov004_021e0b68
        .global func_ov004_021e0bb4
        .thumb
func_ov004_021e0bb4:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x1b4
    str r0, [sp]
    add r5, r1, #0x0
    add r4, r2, #0x0
    mov r0, #0x1
    str r0, [sp, #0x1c]
    ldr r0, _LIT0
    str r0, [sp, #0x58]
    str r0, [sp, #0x5c]
    mov r0, #0x7
    add r1, r4, #0x0
    and r1, r0
    cmp r1, #0x0
    bne .L_28
    ldr r2, [sp, #0x1c8]
    add r1, r2, #0x0
    and r1, r0
    cmp r1, #0x0
    beq .L_32
.L_28:
    mov r0, #0x0
    add sp, #0x1b4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_32:
    sub r0, r4, #0x1
    lsr r0, r0, #0x3
    str r0, [sp, #0x14]
    cmp r0, #0x2
    bge .L_46
    mov r0, #0x0
    add sp, #0x1b4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_46:
    add r0, sp, #0x70
    add r1, r3, #0x0
    lsl r2, r2, #0x3
    bl func_ov004_021e06bc
    str r0, [sp, #0x18]
    add r3, sp, #0x60
    add r2, r5, #0x0
    mov r1, #0x8
.L_58:
    ldrb r0, [r2]
    add r2, r2, #0x1
    strb r0, [r3]
    add r3, r3, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_58
    ldr r0, [sp]
    add r5, #0x8
    add r1, r5, #0x0
    sub r2, r4, #0x1
    bl func_020a7368
    mov r0, #0x5
    str r0, [sp, #0x10]
    ldr r0, [sp, #0x14]
    asr r0, r0, #0x1f
    str r0, [sp, #0x24]
.L_7c:
    ldr r0, [sp, #0x14]
    str r0, [sp, #0xc]
    cmp r0, #0x0
    bgt .L_86
    b .L_1bc
.L_86:
    ldr r1, [sp, #0x24]
    ldr r2, [sp, #0x10]
    asr r3, r2, #0x1f
    bl func_020b3850
    str r0, [sp, #0x28]
    str r1, [sp, #0x8]
.L_94:
    ldr r0, [sp, #0xc]
    asr r1, r0, #0x1f
    lsl r2, r0, #0x0
    ldr r0, [sp, #0x28]
    add r6, r2, r0
    ldr r0, [sp, #0x8]
    adc r1, r0
    add r2, r1, #0x0
    ldr r0, _LIT1
    and r2, r0
    lsr r0, r2, #0x18
    str r0, [sp, #0x30]
    add r2, r1, #0x0
    ldr r0, _LIT2
    and r2, r0
    lsr r0, r2, #0x8
    str r0, [sp, #0x48]
    add r2, r1, #0x0
    ldr r0, _LIT3
    and r2, r0
    add r3, r6, #0x0
    mov r0, #0x0
    and r3, r0
    lsl r0, r2, #0x8
    lsr r5, r3, #0x18
    orr r5, r0
    lsr r0, r2, #0x18
    str r0, [sp, #0x34]
    add r0, r1, #0x0
    mov r2, #0xff
    and r0, r2
    add r3, r6, #0x0
    mov r2, #0x0
    and r3, r2
    lsl r2, r0, #0x18
    lsr r4, r3, #0x8
    orr r4, r2
    lsr r0, r0, #0x8
    str r0, [sp, #0x38]
    add r3, r1, #0x0
    mov r0, #0x0
    and r3, r0
    add r0, r6, #0x0
    ldr r2, _LIT1
    and r0, r2
    lsr r2, r0, #0x18
    lsl r3, r3, #0x8
    orr r3, r2
    lsl r0, r0, #0x8
    str r0, [sp, #0x4c]
    mov r0, #0x0
    and r1, r0
    add r0, r6, #0x0
    ldr r2, _LIT2
    and r0, r2
    lsr r2, r0, #0x8
    str r2, [sp, #0x44]
    lsl r2, r1, #0x18
    ldr r1, [sp, #0x44]
    orr r2, r1
    lsl r7, r0, #0x18
    add r1, r6, #0x0
    str r1, [sp, #0x40]
    mov r0, #0xff
    and r1, r0
    str r1, [sp, #0x40]
    lsl r0, r1, #0x18
    str r0, [sp, #0x3c]
    ldr r0, _LIT3
    and r6, r0
    lsl r1, r6, #0x8
    ldr r0, [sp, #0x3c]
    orr r0, r1
    str r0, [sp, #0x3c]
    mov r0, #0x0
    lsl r1, r0, #0x0
    orr r0, r1
    ldr r1, [sp, #0x3c]
    orr r2, r1
    orr r7, r0
    orr r3, r2
    ldr r0, [sp, #0x4c]
    orr r0, r7
    str r0, [sp, #0x4c]
    ldr r0, [sp, #0x38]
    orr r0, r3
    str r0, [sp, #0x38]
    ldr r0, [sp, #0x4c]
    orr r4, r0
    ldr r1, [sp, #0x34]
    ldr r0, [sp, #0x38]
    orr r1, r0
    str r1, [sp, #0x34]
    orr r5, r4
    mov r1, #0x0
    ldr r0, [sp, #0x34]
    orr r1, r0
    ldr r0, [sp, #0x48]
    orr r0, r5
    str r0, [sp, #0x48]
    mov r2, #0x0
    orr r2, r1
    ldr r1, [sp, #0x30]
    orr r1, r0
    str r1, [sp, #0x30]
    str r1, [sp, #0x50]
    str r2, [sp, #0x54]
    add r0, sp, #0x60
    add r1, sp, #0x50
    lsl r2, r0, #0x0
    bl func_ov004_021e0b68
    ldr r0, [sp, #0xc]
    sub r0, r0, #0x1
    lsl r1, r0, #0x3
    ldr r0, [sp]
    add r4, r0, r1
    add r3, r4, #0x0
    add r2, sp, #0x68
    mov r1, #0x8
.L_184:
    ldrb r0, [r3]
    add r3, r3, #0x1
    strb r0, [r2]
    add r2, r2, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_184
    add r0, sp, #0x70
    ldr r1, [sp, #0x18]
    add r2, sp, #0x60
    lsl r3, r2, #0x0
    bl func_ov004_021dfe74
    add r2, sp, #0x68
    mov r1, #0x8
.L_1a2:
    ldrb r0, [r2]
    add r2, r2, #0x1
    strb r0, [r4]
    add r4, r4, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_1a2
    ldr r0, [sp, #0xc]
    sub r0, r0, #0x1
    str r0, [sp, #0xc]
    cmp r0, #0x0
    ble .L_1bc
    b .L_94
.L_1bc:
    ldr r0, [sp, #0x10]
    sub r0, r0, #0x1
    str r0, [sp, #0x10]
    cmp r0, #0x0
    blt .L_1c8
    b .L_7c
.L_1c8:
    add r0, sp, #0x58
    add r1, sp, #0x60
    mov r2, #0x8
    bl func_020a7440
    cmp r0, #0x0
    beq .L_1da
    mov r0, #0x0
    str r0, [sp, #0x1c]
.L_1da:
    ldr r0, [sp, #0x1c]
    add sp, #0x1b4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
_LIT0: .word 0xa6a6a6a6
_LIT1: .word 0xff000000
_LIT2: .word 0x00ff0000
_LIT3: .word 0x0000ff00
