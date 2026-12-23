; func_ov004_021e0b94 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern func_020a7274
        .extern func_020b375c
        .extern func_ov004_021e0088
        .extern func_ov004_021e066c
        .extern func_ov004_021e0954
        .global func_ov004_021e0b94
        .thumb
func_ov004_021e0b94:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x1d4
    str r0, [sp]
    add r5, r1, #0x0
    add r4, r2, #0x0
    ldr r0, _LIT0
    str r0, [sp, #0x78]
    str r0, [sp, #0x7c]
    mov r0, #0x7
    add r1, r4, #0x0
    and r1, r0
    cmp r1, #0x0
    bne .L_24
    ldr r2, [sp, #0x1e8]
    add r1, r2, #0x0
    and r1, r0
    cmp r1, #0x0
    beq .L_2e
.L_24:
    mov r0, #0x0
    add sp, #0x1d4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_2e:
    lsr r0, r4, #0x3
    str r0, [sp, #0x14]
    cmp r0, #0x2
    bge .L_40
    mov r0, #0x0
    add sp, #0x1d4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
.L_40:
    add r0, sp, #0x90
    add r1, r3, #0x0
    lsl r2, r2, #0x3
    bl func_ov004_021e066c
    str r0, [sp, #0x18]
    ldr r0, [sp]
    add r0, #0x8
    add r1, r5, #0x0
    add r2, r4, #0x0
    bl func_020a7274
    add r3, sp, #0x80
    add r2, sp, #0x78
    mov r1, #0x8
.L_5e:
    ldrb r0, [r2]
    add r2, r2, #0x1
    strb r0, [r3]
    add r3, r3, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_5e
    mov r0, #0x0
    str r0, [sp, #0x10]
    ldr r0, [sp, #0x14]
    asr r0, r0, #0x1f
    str r0, [sp, #0x20]
    ldr r0, [sp, #0x10]
    str r0, [sp, #0x34]
    str r0, [sp, #0x38]
    str r0, [sp, #0x64]
    str r0, [sp, #0x60]
    str r0, [sp, #0x5c]
    str r0, [sp, #0x58]
    str r0, [sp, #0x48]
    str r0, [sp, #0x50]
.L_88:
    mov r0, #0x1
    str r0, [sp, #0xc]
    ldr r0, [sp, #0x14]
    cmp r0, #0x1
    bge .L_94
    b .L_1ce
.L_94:
    ldr r1, [sp, #0x20]
    ldr r2, [sp, #0x10]
    asr r3, r2, #0x1f
    bl func_020b375c
    str r0, [sp, #0x24]
    str r1, [sp, #0x8]
.L_a2:
    ldr r0, [sp, #0xc]
    lsl r1, r0, #0x3
    ldr r0, [sp]
    add r3, r0, r1
    str r3, [sp, #0x2c]
    add r2, sp, #0x88
    mov r1, #0x8
.L_b0:
    ldrb r0, [r3]
    add r3, r3, #0x1
    strb r0, [r2]
    add r2, r2, #0x1
    sub r1, r1, #0x1
    cmp r1, #0x0
    bne .L_b0
    add r0, sp, #0x90
    ldr r1, [sp, #0x18]
    add r2, sp, #0x80
    lsl r3, r2, #0x0
    bl func_ov004_021e0088
    ldr r0, [sp, #0xc]
    asr r1, r0, #0x1f
    lsl r2, r0, #0x0
    ldr r0, [sp, #0x24]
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
    str r0, [sp, #0x68]
    add r2, r1, #0x0
    ldr r0, _LIT3
    and r2, r0
    add r3, r6, #0x0
    ldr r0, [sp, #0x64]
    and r3, r0
    lsl r0, r2, #0x8
    lsr r5, r3, #0x18
    orr r5, r0
    lsr r0, r2, #0x18
    str r0, [sp, #0x3c]
    add r0, r1, #0x0
    mov r2, #0xff
    and r0, r2
    add r3, r6, #0x0
    ldr r2, [sp, #0x60]
    and r3, r2
    lsl r2, r0, #0x18
    lsr r4, r3, #0x8
    orr r4, r2
    lsr r0, r0, #0x8
    str r0, [sp, #0x40]
    add r3, r1, #0x0
    ldr r0, [sp, #0x5c]
    and r3, r0
    add r0, r6, #0x0
    ldr r2, _LIT1
    and r0, r2
    lsr r2, r0, #0x18
    lsl r3, r3, #0x8
    orr r3, r2
    lsl r0, r0, #0x8
    str r0, [sp, #0x6c]
    ldr r0, [sp, #0x58]
    and r1, r0
    add r0, r6, #0x0
    ldr r2, _LIT2
    and r0, r2
    lsr r2, r0, #0x8
    str r2, [sp, #0x54]
    lsl r2, r1, #0x18
    ldr r1, [sp, #0x54]
    orr r2, r1
    lsl r7, r0, #0x18
    add r1, r6, #0x0
    str r1, [sp, #0x4c]
    mov r0, #0xff
    and r1, r0
    str r1, [sp, #0x4c]
    lsl r0, r1, #0x18
    str r0, [sp, #0x44]
    ldr r0, _LIT3
    and r6, r0
    lsl r1, r6, #0x8
    ldr r0, [sp, #0x44]
    orr r0, r1
    str r0, [sp, #0x44]
    ldr r0, [sp, #0x48]
    ldr r1, [sp, #0x50]
    orr r0, r1
    ldr r1, [sp, #0x44]
    orr r2, r1
    orr r7, r0
    orr r3, r2
    ldr r0, [sp, #0x6c]
    orr r0, r7
    str r0, [sp, #0x6c]
    ldr r0, [sp, #0x40]
    orr r0, r3
    str r0, [sp, #0x40]
    ldr r0, [sp, #0x6c]
    orr r4, r0
    ldr r1, [sp, #0x3c]
    ldr r0, [sp, #0x40]
    orr r1, r0
    str r1, [sp, #0x3c]
    orr r5, r4
    ldr r1, [sp, #0x38]
    ldr r0, [sp, #0x3c]
    orr r1, r0
    ldr r0, [sp, #0x68]
    orr r0, r5
    str r0, [sp, #0x68]
    ldr r2, [sp, #0x34]
    orr r2, r1
    ldr r1, [sp, #0x30]
    orr r1, r0
    str r1, [sp, #0x30]
    str r1, [sp, #0x70]
    str r2, [sp, #0x74]
    add r0, sp, #0x80
    add r1, sp, #0x70
    lsl r2, r0, #0x0
    bl func_ov004_021e0954
    add r3, sp, #0x88
    mov r2, #0x8
.L_1ae:
    ldrb r1, [r3]
    add r3, r3, #0x1
    ldr r0, [sp, #0x2c]
    strb r1, [r0]
    add r0, r0, #0x1
    str r0, [sp, #0x2c]
    sub r2, r2, #0x1
    cmp r2, #0x0
    bne .L_1ae
    ldr r0, [sp, #0xc]
    add r1, r0, #0x1
    str r1, [sp, #0xc]
    ldr r0, [sp, #0x14]
    cmp r1, r0
    bgt .L_1ce
    b .L_a2
.L_1ce:
    ldr r0, [sp, #0x10]
    add r0, r0, #0x1
    str r0, [sp, #0x10]
    cmp r0, #0x6
    bge .L_1da
    b .L_88
.L_1da:
    add r3, sp, #0x80
    mov r2, #0x8
.L_1de:
    ldrb r1, [r3]
    add r3, r3, #0x1
    ldr r0, [sp]
    strb r1, [r0]
    add r0, r0, #0x1
    str r0, [sp]
    sub r2, r2, #0x1
    cmp r2, #0x0
    bne .L_1de
    mov r0, #0x1
    add sp, #0x1d4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word 0xa6a6a6a6
_LIT1: .word 0xff000000
_LIT2: .word 0x00ff0000
_LIT3: .word 0x0000ff00
