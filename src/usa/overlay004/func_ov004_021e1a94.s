; func_ov004_021e1a94 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e1acc
        .global func_ov004_021e1a94
        .thumb
func_ov004_021e1a94:
    push {r4, r5, r6, lr}
    sub sp, #0x8
    add r4, r1, #0x0
    add r3, r2, #0x0
    add r2, r0, #0x0
    add r2, #0x8
    str r2, [sp]
    ldrh r6, [r0]
    add r0, sp, #0x0
    asr r1, r6, #0x8
    mov r5, #0xff
    and r1, r5
    lsl r6, r6, #0x8
    ldr r5, _LIT0
    and r6, r5
    orr r1, r6
    lsl r1, r1, #0x10
    lsr r1, r1, #0x10
    add r1, r2, r1
    add r2, r4, #0x0
    bl func_ov004_021e1acc
    add sp, #0x8
    pop {r4, r5, r6}
    pop {r3}
    bx r3
_LIT0: .word 0x0000ff00
