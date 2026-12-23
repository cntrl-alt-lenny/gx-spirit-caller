; func_ov004_021e1d34 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .global func_ov004_021e1d34
        .thumb
func_ov004_021e1d34:
    push {r4, r5, r6, r7}
    mov r3, #0x0
    ldrh r4, [r0]
    asr r7, r4, #0x8
    mov r5, #0xff
    and r7, r5
    lsl r4, r4, #0x8
    ldr r6, _LIT0
    and r4, r6
    orr r7, r4
    lsl r4, r7, #0x10
    lsr r4, r4, #0x10
    str r4, [r1]
    ldrh r1, [r0, #0x2]
    asr r4, r1, #0x8
    and r4, r5
    lsl r1, r1, #0x8
    and r1, r6
    orr r4, r1
    lsl r1, r4, #0x10
    lsr r1, r1, #0x10
    str r1, [r2]
    add r4, r0, #0x6
    ldr r1, [r2]
    add r4, r4, r1
    add r2, r0, #0x0
    cmp r0, r4
    bcs .L_42
.L_38:
    ldrb r1, [r2]
    add r3, r3, r1
    add r2, r2, #0x1
    cmp r2, r4
    bcc .L_38
.L_42:
    ldrh r2, [r4]
    lsl r1, r3, #0x10
    lsr r4, r1, #0x10
    asr r3, r2, #0x8
    mov r1, #0xff
    and r3, r1
    lsl r2, r2, #0x8
    ldr r1, _LIT0
    and r2, r1
    orr r3, r2
    lsl r1, r3, #0x10
    lsr r1, r1, #0x10
    cmp r4, r1
    beq .L_64
    mov r0, #0x0
    pop {r4, r5, r6, r7}
    bx lr
.L_64:
    add r0, r0, #0x6
    pop {r4, r5, r6, r7}
    bx lr
    .short 0x46c0
_LIT0: .word 0x0000ff00
