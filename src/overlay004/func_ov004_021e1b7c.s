; func_ov004_021e1b7c - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_020a7368
        .extern func_020a73d4
        .global func_ov004_021e1b7c
        .thumb
func_ov004_021e1b7c:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    add r5, r0, #0x0
    add r7, r2, #0x0
    add r4, r3, #0x0
    mov r0, #0x0
    strb r0, [r5]
    strb r0, [r5, #0x1]
    strb r0, [r5, #0x2]
    strb r0, [r5, #0x3]
    lsl r0, r1, #0x10
    lsr r0, r0, #0x10
    asr r2, r0, #0x8
    mov r3, #0xff
    and r2, r3
    lsl r1, r0, #0x8
    ldr r0, _LIT0
    and r1, r0
    orr r2, r1
    strh r2, [r5]
    add r2, r4, #0x0
    add r2, #0xb
    mov r1, #0x7
    bic r2, r1
    sub r6, r2, #0x4
    lsl r1, r4, #0x10
    lsr r2, r1, #0x10
    asr r1, r2, #0x8
    and r1, r3
    lsl r2, r2, #0x8
    and r2, r0
    orr r1, r2
    strh r1, [r5, #0x2]
    add r5, r5, #0x4
    add r0, r5, #0x0
    mov r1, #0x0
    add r2, r6, #0x0
    bl func_020a73d4
    add r0, r5, #0x0
    add r1, r7, #0x0
    add r2, r4, #0x0
    bl func_020a7368
    add r0, r5, r6
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word 0x0000ff00
