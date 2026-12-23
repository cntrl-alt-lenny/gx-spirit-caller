; func_ov004_021e1be4 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_020a7368
        .extern func_ov004_021e0da8
        .global func_ov004_021e1be4
        .thumb
func_ov004_021e1be4:
    push {r4, r5, r6, r7, lr}
    sub sp, #0xc
    add r6, r0, #0x0
    str r1, [sp, #0x4]
    add r1, r2, #0x0
    add r7, r3, #0x0
    add r5, r6, #0x0
    mov r4, #0x0
    strb r4, [r1]
    strb r4, [r1, #0x1]
    strb r4, [r1, #0x2]
    strb r4, [r1, #0x3]
    strb r4, [r1, #0x4]
    strb r4, [r1, #0x5]
    strb r4, [r1, #0x6]
    strb r4, [r1, #0x7]
    add r0, r7, #0x0
    sub r0, #0x8
    lsl r0, r0, #0x10
    lsr r3, r0, #0x10
    asr r2, r3, #0x8
    mov r0, #0xff
    and r2, r0
    lsl r3, r3, #0x8
    ldr r0, _LIT0
    and r3, r0
    orr r2, r3
    strh r2, [r1]
    ldr r3, [sp, #0x20]
    cmp r3, #0x0
    beq .L_4e
    mov r0, #0x10
    str r0, [sp]
    add r0, r6, #0x6
    add r2, r7, #0x0
    bl func_ov004_021e0da8
    add r7, #0x8
    b .L_56
.L_4e:
    add r0, r6, #0x6
    add r2, r7, #0x0
    bl func_020a7368
.L_56:
    mov r0, #0x0
    strb r0, [r6]
    strb r0, [r6, #0x1]
    strb r0, [r6, #0x2]
    strb r0, [r6, #0x3]
    strb r0, [r6, #0x4]
    strb r0, [r6, #0x5]
    ldr r0, [sp, #0x4]
    lsl r0, r0, #0x10
    lsr r0, r0, #0x10
    asr r3, r0, #0x8
    mov r1, #0xff
    and r3, r1
    lsl r0, r0, #0x8
    ldr r2, _LIT0
    and r0, r2
    orr r3, r0
    strh r3, [r6]
    lsl r0, r7, #0x10
    lsr r0, r0, #0x10
    asr r3, r0, #0x8
    and r3, r1
    lsl r0, r0, #0x8
    and r0, r2
    orr r3, r0
    strh r3, [r6, #0x2]
    add r0, r5, #0x6
    add r5, r0, r7
    add r1, r6, #0x0
    cmp r6, r5
    bcs .L_9e
.L_94:
    ldrb r0, [r1]
    add r4, r4, r0
    add r1, r1, #0x1
    cmp r1, r5
    bcc .L_94
.L_9e:
    lsl r0, r4, #0x10
    lsr r1, r0, #0x10
    asr r2, r1, #0x8
    mov r0, #0xff
    and r2, r0
    lsl r1, r1, #0x8
    ldr r0, _LIT0
    and r1, r0
    orr r2, r1
    strh r2, [r5]
    add r0, r5, #0x2
    sub r0, r0, r6
    add sp, #0xc
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word 0x0000ff00
