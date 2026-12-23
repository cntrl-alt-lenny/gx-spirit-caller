; func_ov004_021e0880 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02206738
        .extern data_ov004_02208360
        .global func_ov004_021e0880
        .thumb
func_ov004_021e0880:
    push {r4, r5, r6, r7}
    sub sp, #0x20
    add r3, r1, #0x0
    add r1, r2, #0x0
    mov r2, #0x0
    str r2, [sp]
    ldrb r5, [r3, #0x3]
    ldrb r2, [r3, #0x2]
    lsl r4, r2, #0x8
    ldrb r2, [r3]
    lsl r2, r2, #0x18
    ldrb r6, [r3, #0x1]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r4, r2
    eor r5, r4
    str r5, [r0]
    ldrb r5, [r3, #0x7]
    ldrb r2, [r3, #0x6]
    lsl r4, r2, #0x8
    ldrb r2, [r3, #0x4]
    lsl r2, r2, #0x18
    ldrb r6, [r3, #0x5]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r4, r2
    eor r5, r4
    str r5, [r0, #0x4]
    ldrb r5, [r3, #0xb]
    ldrb r2, [r3, #0xa]
    lsl r4, r2, #0x8
    ldrb r2, [r3, #0x8]
    lsl r2, r2, #0x18
    ldrb r6, [r3, #0x9]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r4, r2
    eor r5, r4
    str r5, [r0, #0x8]
    ldrb r5, [r3, #0xf]
    ldrb r2, [r3, #0xe]
    lsl r4, r2, #0x8
    ldrb r2, [r3, #0xc]
    lsl r2, r2, #0x18
    ldrb r6, [r3, #0xd]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r4, r2
    eor r5, r4
    str r5, [r0, #0xc]
    cmp r1, #0x80
    bne .L_ec
    ldr r6, _LIT0
.L_6a:
    ldr r5, [r0, #0xc]
    ldr r1, [r6]
    str r1, [sp, #0xc]
    lsr r1, r5, #0x18
    lsl r2, r1, #0x2
    ldr r1, _LIT1
    ldr r4, [r1, r2]
    mov r1, #0xff
    and r4, r1
    add r2, r5, #0x0
    and r2, r1
    lsl r2, r2, #0x2
    ldr r1, _LIT1
    ldr r7, [r1, r2]
    ldr r1, _LIT2
    and r7, r1
    ldr r3, [r0]
    lsr r2, r5, #0x10
    mov r1, #0xff
    and r2, r1
    lsl r2, r2, #0x2
    ldr r1, _LIT1
    ldr r2, [r1, r2]
    ldr r1, _LIT3
    and r2, r1
    eor r3, r2
    lsr r2, r5, #0x8
    mov r1, #0xff
    and r2, r1
    lsl r2, r2, #0x2
    ldr r1, _LIT1
    ldr r2, [r1, r2]
    ldr r1, _LIT4
    and r2, r1
    eor r3, r2
    eor r7, r3
    eor r4, r7
    ldr r1, [sp, #0xc]
    eor r1, r4
    str r1, [sp, #0xc]
    str r1, [r0, #0x10]
    ldr r2, [r0, #0x4]
    ldr r1, [r0, #0x10]
    eor r2, r1
    str r2, [r0, #0x14]
    ldr r2, [r0, #0x8]
    ldr r1, [r0, #0x14]
    eor r2, r1
    str r2, [r0, #0x18]
    ldr r2, [r0, #0xc]
    ldr r1, [r0, #0x18]
    eor r2, r1
    str r2, [r0, #0x1c]
    add r6, r6, #0x4
    ldr r1, [sp]
    add r1, r1, #0x1
    str r1, [sp]
    cmp r1, #0xa
    blt .L_e8
    mov r0, #0xa
    add sp, #0x20
    pop {r4, r5, r6, r7}
    bx lr
.L_e8:
    add r0, #0x10
    b .L_6a
.L_ec:
    ldrb r5, [r3, #0x13]
    ldrb r2, [r3, #0x12]
    lsl r4, r2, #0x8
    ldrb r2, [r3, #0x10]
    lsl r2, r2, #0x18
    ldrb r6, [r3, #0x11]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r4, r2
    eor r5, r4
    str r5, [r0, #0x10]
    ldrb r5, [r3, #0x17]
    ldrb r2, [r3, #0x16]
    lsl r4, r2, #0x8
    ldrb r2, [r3, #0x14]
    lsl r2, r2, #0x18
    ldrb r6, [r3, #0x15]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r4, r2
    eor r5, r4
    str r5, [r0, #0x14]
    cmp r1, #0xc0
    bne .L_1b0
    ldr r6, _LIT0
.L_11e:
    ldr r5, [r0, #0x14]
    ldr r1, [r6]
    str r1, [sp, #0x10]
    lsr r1, r5, #0x18
    lsl r2, r1, #0x2
    ldr r1, _LIT1
    ldr r4, [r1, r2]
    mov r1, #0xff
    and r4, r1
    add r2, r5, #0x0
    and r2, r1
    lsl r2, r2, #0x2
    ldr r1, _LIT1
    ldr r7, [r1, r2]
    ldr r1, _LIT2
    and r7, r1
    ldr r3, [r0]
    lsr r2, r5, #0x10
    mov r1, #0xff
    and r2, r1
    lsl r2, r2, #0x2
    ldr r1, _LIT1
    ldr r2, [r1, r2]
    ldr r1, _LIT3
    and r2, r1
    eor r3, r2
    lsr r2, r5, #0x8
    mov r1, #0xff
    and r2, r1
    lsl r2, r2, #0x2
    ldr r1, _LIT1
    ldr r2, [r1, r2]
    ldr r1, _LIT4
    and r2, r1
    eor r3, r2
    eor r7, r3
    eor r4, r7
    ldr r1, [sp, #0x10]
    eor r1, r4
    str r1, [sp, #0x10]
    str r1, [r0, #0x18]
    ldr r2, [r0, #0x4]
    ldr r1, [r0, #0x18]
    eor r2, r1
    str r2, [r0, #0x1c]
    ldr r2, [r0, #0x8]
    ldr r1, [r0, #0x1c]
    eor r2, r1
    str r2, [r0, #0x20]
    ldr r2, [r0, #0xc]
    ldr r1, [r0, #0x20]
    eor r2, r1
    str r2, [r0, #0x24]
    add r6, r6, #0x4
    ldr r1, [sp]
    add r1, r1, #0x1
    str r1, [sp]
    cmp r1, #0x8
    blt .L_19c
    mov r0, #0xc
    add sp, #0x20
    pop {r4, r5, r6, r7}
    bx lr
.L_19c:
    ldr r2, [r0, #0x10]
    ldr r1, [r0, #0x24]
    eor r2, r1
    str r2, [r0, #0x28]
    ldr r2, [r0, #0x14]
    ldr r1, [r0, #0x28]
    eor r2, r1
    str r2, [r0, #0x2c]
    add r0, #0x18
    b .L_11e
.L_1b0:
    ldrb r5, [r3, #0x1b]
    ldrb r2, [r3, #0x1a]
    lsl r4, r2, #0x8
    ldrb r2, [r3, #0x18]
    lsl r2, r2, #0x18
    ldrb r6, [r3, #0x19]
    lsl r6, r6, #0x10
    eor r2, r6
    eor r4, r2
    eor r5, r4
    str r5, [r0, #0x18]
    ldrb r5, [r3, #0x1f]
    ldrb r2, [r3, #0x1e]
    lsl r4, r2, #0x8
    ldrb r2, [r3, #0x1c]
    lsl r2, r2, #0x18
    ldrb r3, [r3, #0x1d]
    lsl r3, r3, #0x10
    eor r2, r3
    eor r4, r2
    eor r5, r4
    str r5, [r0, #0x1c]
    ldr r2, _LIT5
    cmp r1, r2
    bne .L_2c8
    ldr r1, _LIT0
    str r1, [sp, #0x4]
    ldr r7, _LIT1
.L_1e8:
    ldr r6, [r0, #0x1c]
    ldr r1, [sp, #0x4]
    ldr r1, [r1]
    str r1, [sp, #0x8]
    lsr r1, r6, #0x18
    lsl r1, r1, #0x2
    ldr r5, [r7, r1]
    mov r1, #0xff
    and r5, r1
    add r2, r6, #0x0
    and r2, r1
    lsl r1, r2, #0x2
    ldr r4, [r7, r1]
    ldr r1, _LIT2
    and r4, r1
    ldr r3, [r0]
    lsr r2, r6, #0x10
    mov r1, #0xff
    and r2, r1
    lsl r1, r2, #0x2
    ldr r1, [r7, r1]
    str r1, [sp, #0x14]
    ldr r2, _LIT3
    and r1, r2
    str r1, [sp, #0x14]
    eor r3, r1
    lsr r2, r6, #0x8
    mov r1, #0xff
    and r2, r1
    lsl r1, r2, #0x2
    ldr r2, [r7, r1]
    ldr r1, _LIT4
    and r2, r1
    eor r3, r2
    eor r4, r3
    eor r5, r4
    ldr r1, [sp, #0x8]
    eor r1, r5
    str r1, [sp, #0x8]
    str r1, [r0, #0x20]
    ldr r2, [r0, #0x4]
    ldr r1, [r0, #0x20]
    eor r2, r1
    str r2, [r0, #0x24]
    ldr r2, [r0, #0x8]
    ldr r1, [r0, #0x24]
    eor r2, r1
    str r2, [r0, #0x28]
    ldr r2, [r0, #0xc]
    ldr r1, [r0, #0x28]
    eor r2, r1
    str r2, [r0, #0x2c]
    ldr r1, [sp, #0x4]
    add r1, r1, #0x4
    str r1, [sp, #0x4]
    ldr r1, [sp]
    add r1, r1, #0x1
    str r1, [sp]
    cmp r1, #0x7
    blt .L_268
    mov r0, #0xe
    add sp, #0x20
    pop {r4, r5, r6, r7}
    bx lr
.L_268:
    ldr r6, [r0, #0x2c]
    add r2, r6, #0x0
    mov r1, #0xff
    and r2, r1
    lsl r1, r2, #0x2
    ldr r5, [r7, r1]
    mov r1, #0xff
    and r5, r1
    lsr r2, r6, #0x8
    and r2, r1
    lsl r1, r2, #0x2
    ldr r4, [r7, r1]
    ldr r1, _LIT2
    and r4, r1
    ldr r3, [r0, #0x10]
    lsr r1, r6, #0x18
    lsl r1, r1, #0x2
    ldr r1, [r7, r1]
    str r1, [sp, #0x18]
    ldr r2, _LIT3
    and r1, r2
    str r1, [sp, #0x18]
    eor r3, r1
    lsr r2, r6, #0x10
    mov r1, #0xff
    and r2, r1
    lsl r1, r2, #0x2
    ldr r2, [r7, r1]
    ldr r1, _LIT4
    and r2, r1
    eor r3, r2
    eor r4, r3
    eor r5, r4
    str r5, [r0, #0x30]
    ldr r2, [r0, #0x14]
    ldr r1, [r0, #0x30]
    eor r2, r1
    str r2, [r0, #0x34]
    ldr r2, [r0, #0x18]
    ldr r1, [r0, #0x34]
    eor r2, r1
    str r2, [r0, #0x38]
    ldr r2, [r0, #0x1c]
    ldr r1, [r0, #0x38]
    eor r2, r1
    str r2, [r0, #0x3c]
    add r0, #0x20
    b .L_1e8
.L_2c8:
    ldr r0, [sp]
    add sp, #0x20
    pop {r4, r5, r6, r7}
    bx lr
_LIT0: .word data_ov004_02206738
_LIT1: .word data_ov004_02208360
_LIT2: .word 0x0000ff00
_LIT3: .word 0xff000000
_LIT4: .word 0x00ff0000
_LIT5: .word 0x00000100
