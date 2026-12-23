; func_ov004_021e1acc - byte-exact Thumb disassembly of JPN overlay 4.

        .text
        .global func_ov004_021e1acc
        .thumb
func_ov004_021e1acc:
    push {r4, r5, r6, r7}
    add r5, r0, #0x0
    add r4, r2, #0x0
    add r2, r3, #0x0
    ldr r0, [r5]
    cmp r0, r1
    bcc .L_14
    mov r0, #0x0
    pop {r4, r5, r6, r7}
    bx lr
.L_14:
    ldrh r1, [r0]
    asr r7, r1, #0x8
    mov r3, #0xff
    and r7, r3
    lsl r1, r1, #0x8
    ldr r6, _LIT0
    and r1, r6
    orr r7, r1
    lsl r1, r7, #0x10
    lsr r1, r1, #0x10
    str r1, [r4]
    ldrh r1, [r0, #0x2]
    asr r4, r1, #0x8
    and r4, r3
    lsl r1, r1, #0x8
    and r1, r6
    orr r4, r1
    lsl r1, r4, #0x10
    lsr r1, r1, #0x10
    str r1, [r2]
    add r0, r0, #0x4
    ldr r2, [r2]
    add r2, #0xb
    mov r1, #0x7
    bic r2, r1
    sub r1, r2, #0x4
    add r1, r0, r1
    str r1, [r5]
    pop {r4, r5, r6, r7}
    bx lr
_LIT0: .word 0x0000ff00
