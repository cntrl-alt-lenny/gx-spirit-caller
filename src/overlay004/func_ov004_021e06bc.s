; func_ov004_021e06bc - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02206760
        .extern data_ov004_02206b60
        .extern data_ov004_02208360
        .extern data_ov004_02208760
        .extern data_ov004_02208b60
        .extern func_ov004_021e0880
        .global func_ov004_021e06bc
        .thumb
func_ov004_021e06bc:
    push {r4, r5, r6, r7, lr}
    sub sp, #0xc
    add r4, r0, #0x0
    bl func_ov004_021e0880
    str r0, [sp]
    mov r6, #0x0
    lsl r5, r0, #0x2
    cmp r5, #0x0
    ble .L_64
    str r4, [sp, #0x4]
    lsl r0, r5, #0x2
    add r3, r4, r0
.L_1a:
    ldr r0, [sp, #0x4]
    ldr r2, [r0]
    ldr r1, [r3]
    str r1, [r0]
    str r2, [r3]
    add r0, r6, #0x1
    lsl r2, r0, #0x2
    ldr r1, [r4, r2]
    add r0, r5, #0x1
    lsl r7, r0, #0x2
    ldr r0, [r4, r7]
    str r0, [r4, r2]
    str r1, [r4, r7]
    add r0, r6, #0x2
    lsl r2, r0, #0x2
    ldr r1, [r4, r2]
    add r0, r5, #0x2
    lsl r7, r0, #0x2
    ldr r0, [r4, r7]
    str r0, [r4, r2]
    str r1, [r4, r7]
    add r0, r6, #0x3
    lsl r2, r0, #0x2
    ldr r1, [r4, r2]
    add r0, r5, #0x3
    lsl r7, r0, #0x2
    ldr r0, [r4, r7]
    str r0, [r4, r2]
    str r1, [r4, r7]
    ldr r0, [sp, #0x4]
    add r0, #0x10
    str r0, [sp, #0x4]
    add r6, r6, #0x4
    sub r3, #0x10
    sub r5, r5, #0x4
    cmp r6, r5
    blt .L_1a
.L_64:
    mov r0, #0x1
    str r0, [sp, #0x8]
    ldr r0, [sp]
    cmp r0, #0x1
    bgt .L_70
    b .L_1a4
.L_70:
    ldr r2, _LIT0
    mov r0, #0xff
.L_74:
    add r4, #0x10
    ldr r5, [r4]
    add r1, r5, #0x0
    and r1, r0
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r3, r1, #0x2
    ldr r1, _LIT1
    ldr r3, [r1, r3]
    lsr r1, r5, #0x8
    and r1, r0
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r6, r1, #0x2
    ldr r1, _LIT2
    ldr r7, [r1, r6]
    lsr r1, r5, #0x18
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r6, r1, #0x2
    ldr r1, _LIT3
    ldr r1, [r1, r6]
    lsr r5, r5, #0x10
    and r5, r0
    lsl r5, r5, #0x2
    ldr r5, [r2, r5]
    and r5, r0
    lsl r6, r5, #0x2
    ldr r5, _LIT4
    ldr r5, [r5, r6]
    eor r1, r5
    eor r7, r1
    eor r3, r7
    str r3, [r4]
    ldr r5, [r4, #0x4]
    add r1, r5, #0x0
    and r1, r0
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r3, r1, #0x2
    ldr r1, _LIT1
    ldr r3, [r1, r3]
    lsr r1, r5, #0x8
    and r1, r0
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r6, r1, #0x2
    ldr r1, _LIT2
    ldr r7, [r1, r6]
    lsr r1, r5, #0x18
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r6, r1, #0x2
    ldr r1, _LIT3
    ldr r1, [r1, r6]
    lsr r5, r5, #0x10
    and r5, r0
    lsl r5, r5, #0x2
    ldr r5, [r2, r5]
    and r5, r0
    lsl r6, r5, #0x2
    ldr r5, _LIT4
    ldr r5, [r5, r6]
    eor r1, r5
    eor r7, r1
    eor r3, r7
    str r3, [r4, #0x4]
    ldr r5, [r4, #0x8]
    add r1, r5, #0x0
    and r1, r0
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r3, r1, #0x2
    ldr r1, _LIT1
    ldr r3, [r1, r3]
    lsr r1, r5, #0x8
    and r1, r0
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r6, r1, #0x2
    ldr r1, _LIT2
    ldr r7, [r1, r6]
    lsr r1, r5, #0x18
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r6, r1, #0x2
    ldr r1, _LIT3
    ldr r1, [r1, r6]
    lsr r5, r5, #0x10
    and r5, r0
    lsl r5, r5, #0x2
    ldr r5, [r2, r5]
    and r5, r0
    lsl r6, r5, #0x2
    ldr r5, _LIT4
    ldr r5, [r5, r6]
    eor r1, r5
    eor r7, r1
    eor r3, r7
    str r3, [r4, #0x8]
    ldr r5, [r4, #0xc]
    add r1, r5, #0x0
    and r1, r0
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r3, r1, #0x2
    ldr r1, _LIT1
    ldr r3, [r1, r3]
    lsr r1, r5, #0x8
    and r1, r0
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r6, r1, #0x2
    ldr r1, _LIT2
    ldr r7, [r1, r6]
    lsr r1, r5, #0x18
    lsl r1, r1, #0x2
    ldr r1, [r2, r1]
    and r1, r0
    lsl r6, r1, #0x2
    ldr r1, _LIT3
    ldr r1, [r1, r6]
    lsr r5, r5, #0x10
    and r5, r0
    lsl r5, r5, #0x2
    ldr r5, [r2, r5]
    and r5, r0
    lsl r6, r5, #0x2
    ldr r5, _LIT4
    ldr r5, [r5, r6]
    eor r1, r5
    eor r7, r1
    eor r3, r7
    str r3, [r4, #0xc]
    ldr r1, [sp, #0x8]
    add r3, r1, #0x1
    str r3, [sp, #0x8]
    ldr r1, [sp]
    cmp r3, r1
    bge .L_1a4
    b .L_74
.L_1a4:
    ldr r0, [sp]
    add sp, #0xc
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_02208360
_LIT1: .word data_ov004_02206b60
_LIT2: .word data_ov004_02206760
_LIT3: .word data_ov004_02208760
_LIT4: .word data_ov004_02208b60
