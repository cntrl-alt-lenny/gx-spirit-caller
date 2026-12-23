; func_ov004_021f70f0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02209624
        .extern data_ov004_022939c8
        .global func_ov004_021f70f0
        .arm
func_ov004_021f70f0:
    ldr r2, _LIT0
    cmp r0, #0x4
    ldr r3, [r2]
    ldrh r3, [r3, #0x10]
    strh r3, [r1]
    ldrh r3, [r1]
    add r3, r3, #0xc
    strh r3, [r1, #0x4]
    addls pc, pc, r0, lsl #0x2
    bx lr
    bx lr
    b .L_3c
    b .L_70
    b .L_90
    b .L_b4
.L_3c:
    ldr r3, [r2]
    ldr r0, _LIT1
    ldrh ip, [r3, #0x12]
    ldrb r3, [r3, #0x1a]
    add r3, ip, r3
    strh r3, [r1, #0x2]
    ldr r2, [r2]
    ldrh r3, [r1, #0x2]
    ldrb r2, [r2, #0x1b]
    ldrb r0, [r0, r2]
    add r0, r3, r0
    strh r0, [r1, #0x6]
    bx lr
.L_70:
    ldr r0, [r2]
    ldrh r0, [r0, #0x12]
    sub r0, r0, #0xd
    strh r0, [r1, #0x2]
    ldr r0, [r2]
    ldrh r0, [r0, #0x12]
    strh r0, [r1, #0x6]
    bx lr
.L_90:
    ldr r0, [r2]
    ldrh r2, [r0, #0x12]
    ldrb r0, [r0, #0x19]
    add r0, r2, r0
    strh r0, [r1, #0x2]
    ldrh r0, [r1, #0x2]
    add r0, r0, #0xd
    strh r0, [r1, #0x6]
    bx lr
.L_b4:
    ldr r0, [r2]
    ldrh r0, [r0, #0x12]
    strh r0, [r1, #0x2]
    ldr r0, [r2]
    ldrh r2, [r1, #0x2]
    ldrb r0, [r0, #0x19]
    add r0, r2, r0
    strh r0, [r1, #0x6]
    bx lr
_LIT0: .word data_ov004_022939c8
_LIT1: .word data_ov004_02209624
