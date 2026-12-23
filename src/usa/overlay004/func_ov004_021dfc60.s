; func_ov004_021dfc60 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern data_ov004_02206500
        .extern data_ov004_02206900
        .extern data_ov004_02206d00
        .extern data_ov004_02208500
        .extern data_ov004_02208900
        .global func_ov004_021dfc60
        .thumb
func_ov004_021dfc60:
    push {r4, r5, r6, r7}
    sub sp, #0x60
    add r4, r1, #0x0
    add r1, r2, #0x0
    str r3, [sp]
    ldr r2, [r0]
    str r2, [sp, #0x4]
    ldrb r5, [r1, #0x3]
    ldrb r2, [r1, #0x2]
    lsl r3, r2, #0x8
    ldrb r2, [r1]
    lsl r2, r2, #0x18
    ldrb r6, [r1, #0x1]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r3, r2
    eor r5, r3
    ldr r2, [sp, #0x4]
    eor r2, r5
    str r2, [sp, #0x4]
    ldr r2, [r0, #0x4]
    str r2, [sp, #0x8]
    ldrb r5, [r1, #0x7]
    ldrb r2, [r1, #0x6]
    lsl r3, r2, #0x8
    ldrb r2, [r1, #0x4]
    lsl r2, r2, #0x18
    ldrb r6, [r1, #0x5]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r3, r2
    eor r5, r3
    ldr r2, [sp, #0x8]
    eor r2, r5
    str r2, [sp, #0x8]
    ldr r2, [r0, #0x8]
    str r2, [sp, #0x2c]
    ldrb r5, [r1, #0xb]
    ldrb r2, [r1, #0xa]
    lsl r3, r2, #0x8
    ldrb r2, [r1, #0x8]
    lsl r2, r2, #0x18
    ldrb r6, [r1, #0x9]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r3, r2
    eor r5, r3
    ldr r2, [sp, #0x2c]
    eor r2, r5
    str r2, [sp, #0x2c]
    ldr r6, [r0, #0xc]
    ldrb r5, [r1, #0xf]
    ldrb r2, [r1, #0xe]
    lsl r3, r2, #0x8
    ldrb r2, [r1, #0xc]
    lsl r2, r2, #0x18
    ldrb r1, [r1, #0xd]
    lsl r1, r1, #0x10
    eor r2, r1
    eor r3, r2
    eor r5, r3
    eor r6, r5
    asr r1, r4, #0x1
    str r1, [sp, #0xc]
    mov r2, #0xff
.L_82:
    ldr r1, [r0, #0x10]
    str r1, [sp, #0x10]
    ldr r1, [sp, #0x8]
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT0
    ldr r5, [r1, r3]
    ldr r1, [sp, #0x2c]
    lsr r1, r1, #0x8
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT1
    ldr r4, [r1, r3]
    ldr r1, [sp, #0x4]
    lsr r1, r1, #0x18
    lsl r3, r1, #0x2
    ldr r1, _LIT2
    ldr r7, [r1, r3]
    lsr r1, r6, #0x10
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT3
    ldr r1, [r1, r3]
    eor r7, r1
    eor r4, r7
    eor r5, r4
    ldr r1, [sp, #0x10]
    eor r1, r5
    str r1, [sp, #0x10]
    ldr r1, [r0, #0x14]
    str r1, [sp, #0x14]
    ldr r1, [sp, #0x2c]
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT0
    ldr r5, [r1, r3]
    lsr r1, r6, #0x8
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT1
    ldr r4, [r1, r3]
    ldr r1, [sp, #0x8]
    lsr r1, r1, #0x18
    lsl r3, r1, #0x2
    ldr r1, _LIT2
    ldr r7, [r1, r3]
    ldr r1, [sp, #0x4]
    lsr r1, r1, #0x10
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT3
    ldr r1, [r1, r3]
    eor r7, r1
    eor r4, r7
    eor r5, r4
    ldr r1, [sp, #0x14]
    eor r1, r5
    str r1, [sp, #0x14]
    ldr r5, [r0, #0x18]
    add r1, r6, #0x0
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT0
    ldr r4, [r1, r3]
    ldr r1, [sp, #0x4]
    lsr r1, r1, #0x8
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT1
    ldr r1, [r1, r3]
    str r1, [sp, #0x18]
    ldr r1, [sp, #0x2c]
    lsr r1, r1, #0x18
    lsl r3, r1, #0x2
    ldr r1, _LIT2
    ldr r7, [r1, r3]
    ldr r1, [sp, #0x8]
    lsr r1, r1, #0x10
    and r1, r2
    lsl r3, r1, #0x2
    ldr r1, _LIT3
    ldr r1, [r1, r3]
    eor r7, r1
    ldr r1, [sp, #0x18]
    eor r1, r7
    str r1, [sp, #0x18]
    eor r4, r1
    eor r5, r4
    ldr r1, [r0, #0x1c]
    ldr r3, [sp, #0x4]
    and r3, r2
    str r3, [sp, #0x4]
    lsl r4, r3, #0x2
    ldr r3, _LIT0
    ldr r3, [r3, r4]
    str r3, [sp, #0x30]
    ldr r3, [sp, #0x8]
    lsr r3, r3, #0x8
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT1
    ldr r7, [r3, r4]
    lsr r3, r6, #0x18
    lsl r4, r3, #0x2
    ldr r3, _LIT2
    ldr r6, [r3, r4]
    ldr r3, [sp, #0x2c]
    lsr r3, r3, #0x10
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT3
    ldr r3, [r3, r4]
    eor r6, r3
    eor r7, r6
    ldr r3, [sp, #0x30]
    eor r3, r7
    str r3, [sp, #0x30]
    eor r1, r3
    add r0, #0x20
    ldr r3, [sp, #0xc]
    sub r3, r3, #0x1
    str r3, [sp, #0xc]
    cmp r3, #0x0
    beq .L_26e
    ldr r3, [r0]
    str r3, [sp, #0x4]
    ldr r3, [sp, #0x14]
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT0
    ldr r6, [r3, r4]
    lsr r3, r5, #0x8
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT1
    ldr r3, [r3, r4]
    str r3, [sp, #0x34]
    ldr r3, [sp, #0x10]
    lsr r3, r3, #0x18
    lsl r4, r3, #0x2
    ldr r3, _LIT2
    ldr r7, [r3, r4]
    lsr r3, r1, #0x10
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT3
    ldr r3, [r3, r4]
    eor r7, r3
    ldr r3, [sp, #0x34]
    eor r3, r7
    str r3, [sp, #0x34]
    eor r6, r3
    ldr r3, [sp, #0x4]
    eor r3, r6
    str r3, [sp, #0x4]
    ldr r3, [r0, #0x4]
    str r3, [sp, #0x8]
    add r3, r5, #0x0
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT0
    ldr r6, [r3, r4]
    lsr r3, r1, #0x8
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT1
    ldr r3, [r3, r4]
    str r3, [sp, #0x38]
    ldr r3, [sp, #0x14]
    lsr r3, r3, #0x18
    lsl r4, r3, #0x2
    ldr r3, _LIT2
    ldr r7, [r3, r4]
    ldr r3, [sp, #0x10]
    lsr r3, r3, #0x10
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT3
    ldr r3, [r3, r4]
    eor r7, r3
    ldr r3, [sp, #0x38]
    eor r3, r7
    str r3, [sp, #0x38]
    eor r6, r3
    ldr r3, [sp, #0x8]
    eor r3, r6
    str r3, [sp, #0x8]
    ldr r3, [r0, #0x8]
    str r3, [sp, #0x2c]
    add r3, r1, #0x0
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT0
    ldr r6, [r3, r4]
    ldr r3, [sp, #0x10]
    lsr r3, r3, #0x8
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT1
    ldr r3, [r3, r4]
    str r3, [sp, #0x1c]
    lsr r3, r5, #0x18
    lsl r4, r3, #0x2
    ldr r3, _LIT2
    ldr r7, [r3, r4]
    ldr r3, [sp, #0x14]
    lsr r3, r3, #0x10
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT3
    ldr r3, [r3, r4]
    eor r7, r3
    ldr r3, [sp, #0x1c]
    eor r3, r7
    str r3, [sp, #0x1c]
    eor r6, r3
    ldr r3, [sp, #0x2c]
    eor r3, r6
    str r3, [sp, #0x2c]
    ldr r6, [r0, #0xc]
    ldr r3, [sp, #0x10]
    and r3, r2
    str r3, [sp, #0x10]
    lsl r4, r3, #0x2
    ldr r3, _LIT0
    ldr r7, [r3, r4]
    ldr r3, [sp, #0x14]
    lsr r3, r3, #0x8
    and r3, r2
    lsl r4, r3, #0x2
    ldr r3, _LIT1
    ldr r3, [r3, r4]
    lsr r1, r1, #0x18
    lsl r4, r1, #0x2
    ldr r1, _LIT2
    ldr r1, [r1, r4]
    lsr r4, r5, #0x10
    and r4, r2
    lsl r5, r4, #0x2
    ldr r4, _LIT3
    ldr r4, [r4, r5]
    eor r1, r4
    eor r3, r1
    eor r7, r3
    eor r6, r7
    b .L_82
.L_26e:
    ldr r3, [r0]
    ldr r4, [sp, #0x14]
    mov r2, #0xff
    and r4, r2
    lsl r4, r4, #0x2
    ldr r2, _LIT4
    ldr r6, [r2, r4]
    str r6, [sp, #0x20]
    mov r4, #0xff
    and r6, r4
    str r6, [sp, #0x20]
    lsr r6, r5, #0x8
    and r6, r4
    lsl r4, r6, #0x2
    ldr r7, [r2, r4]
    ldr r4, _LIT5
    and r7, r4
    ldr r4, [sp, #0x10]
    lsr r4, r4, #0x18
    lsl r4, r4, #0x2
    ldr r4, [r2, r4]
    str r4, [sp, #0x54]
    ldr r6, _LIT6
    and r4, r6
    str r4, [sp, #0x54]
    lsr r4, r1, #0x10
    str r4, [sp, #0x40]
    mov r6, #0xff
    and r4, r6
    str r4, [sp, #0x40]
    lsl r4, r4, #0x2
    ldr r4, [r2, r4]
    str r4, [sp, #0x3c]
    ldr r4, _LIT7
    ldr r6, [sp, #0x3c]
    and r6, r4
    str r6, [sp, #0x3c]
    ldr r4, [sp, #0x54]
    eor r4, r6
    str r4, [sp, #0x54]
    eor r7, r4
    ldr r4, [sp, #0x20]
    eor r4, r7
    str r4, [sp, #0x20]
    eor r3, r4
    lsr r6, r3, #0x18
    ldr r4, [sp]
    strb r6, [r4]
    lsr r6, r3, #0x10
    strb r6, [r4, #0x1]
    lsr r6, r3, #0x8
    strb r6, [r4, #0x2]
    strb r3, [r4, #0x3]
    ldr r3, [r0, #0x4]
    add r6, r5, #0x0
    mov r4, #0xff
    and r6, r4
    lsl r4, r6, #0x2
    ldr r6, [r2, r4]
    str r6, [sp, #0x24]
    mov r4, #0xff
    and r6, r4
    str r6, [sp, #0x24]
    lsr r6, r1, #0x8
    and r6, r4
    lsl r4, r6, #0x2
    ldr r7, [r2, r4]
    ldr r4, _LIT5
    and r7, r4
    ldr r4, [sp, #0x14]
    lsr r4, r4, #0x18
    lsl r4, r4, #0x2
    ldr r4, [r2, r4]
    str r4, [sp, #0x58]
    ldr r6, _LIT6
    and r4, r6
    str r4, [sp, #0x58]
    ldr r4, [sp, #0x10]
    lsr r4, r4, #0x10
    str r4, [sp, #0x48]
    mov r6, #0xff
    and r4, r6
    str r4, [sp, #0x48]
    lsl r4, r4, #0x2
    ldr r4, [r2, r4]
    str r4, [sp, #0x44]
    ldr r4, _LIT7
    ldr r6, [sp, #0x44]
    and r6, r4
    str r6, [sp, #0x44]
    ldr r4, [sp, #0x58]
    eor r4, r6
    str r4, [sp, #0x58]
    eor r7, r4
    ldr r4, [sp, #0x24]
    eor r4, r7
    str r4, [sp, #0x24]
    eor r3, r4
    lsr r6, r3, #0x18
    ldr r4, [sp]
    strb r6, [r4, #0x4]
    lsr r6, r3, #0x10
    strb r6, [r4, #0x5]
    lsr r6, r3, #0x8
    strb r6, [r4, #0x6]
    strb r3, [r4, #0x7]
    ldr r3, [r0, #0x8]
    add r6, r1, #0x0
    mov r4, #0xff
    and r6, r4
    lsl r4, r6, #0x2
    ldr r6, [r2, r4]
    str r6, [sp, #0x28]
    mov r4, #0xff
    and r6, r4
    str r6, [sp, #0x28]
    ldr r4, [sp, #0x10]
    lsr r6, r4, #0x8
    mov r4, #0xff
    and r6, r4
    lsl r4, r6, #0x2
    ldr r7, [r2, r4]
    ldr r4, _LIT5
    and r7, r4
    lsr r4, r5, #0x18
    lsl r4, r4, #0x2
    ldr r4, [r2, r4]
    str r4, [sp, #0x5c]
    ldr r6, _LIT6
    and r4, r6
    str r4, [sp, #0x5c]
    ldr r4, [sp, #0x14]
    lsr r4, r4, #0x10
    str r4, [sp, #0x50]
    mov r6, #0xff
    and r4, r6
    str r4, [sp, #0x50]
    lsl r4, r4, #0x2
    ldr r4, [r2, r4]
    str r4, [sp, #0x4c]
    ldr r4, _LIT7
    ldr r6, [sp, #0x4c]
    and r6, r4
    str r6, [sp, #0x4c]
    ldr r4, [sp, #0x5c]
    eor r4, r6
    str r4, [sp, #0x5c]
    eor r7, r4
    ldr r4, [sp, #0x28]
    eor r4, r7
    str r4, [sp, #0x28]
    eor r3, r4
    lsr r6, r3, #0x18
    ldr r4, [sp]
    strb r6, [r4, #0x8]
    lsr r6, r3, #0x10
    strb r6, [r4, #0x9]
    lsr r6, r3, #0x8
    strb r6, [r4, #0xa]
    strb r3, [r4, #0xb]
    ldr r6, [r0, #0xc]
    ldr r3, [sp, #0x10]
    mov r0, #0xff
    and r3, r0
    str r3, [sp, #0x10]
    lsl r0, r3, #0x2
    ldr r4, [r2, r0]
    mov r0, #0xff
    and r4, r0
    ldr r0, [sp, #0x14]
    lsr r3, r0, #0x8
    mov r0, #0xff
    and r3, r0
    lsl r0, r3, #0x2
    ldr r3, [r2, r0]
    ldr r0, _LIT5
    and r3, r0
    lsr r0, r1, #0x18
    lsl r0, r0, #0x2
    ldr r0, [r2, r0]
    ldr r1, _LIT6
    and r0, r1
    lsr r5, r5, #0x10
    mov r1, #0xff
    and r5, r1
    lsl r1, r5, #0x2
    ldr r2, [r2, r1]
    ldr r1, _LIT7
    and r2, r1
    eor r0, r2
    eor r3, r0
    eor r4, r3
    eor r6, r4
    lsr r1, r6, #0x18
    ldr r0, [sp]
    strb r1, [r0, #0xc]
    lsr r1, r6, #0x10
    strb r1, [r0, #0xd]
    lsr r1, r6, #0x8
    strb r1, [r0, #0xe]
    strb r6, [r0, #0xf]
    add sp, #0x60
    pop {r4, r5, r6, r7}
    bx lr
    .short 0x46c0
_LIT0: .word data_ov004_02206900
_LIT1: .word data_ov004_02206500
_LIT2: .word data_ov004_02208500
_LIT3: .word data_ov004_02208900
_LIT4: .word data_ov004_02206d00
_LIT5: .word 0x0000ff00
_LIT6: .word 0xff000000
_LIT7: .word 0x00ff0000
