; func_ov004_021f17ec - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220ad70
        .extern data_ov004_02293bc8
        .extern data_ov004_02293bd4
        .extern func_02044328
        .extern func_0208ff1c
        .extern func_020945f4
        .extern func_ov004_021e37f0
        .extern func_ov004_021e3b10
        .extern func_ov004_021e3bb8
        .extern func_ov004_021e7908
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021eeb2c
        .extern func_ov004_021ef8e4
        .extern func_ov004_021f2b4c
        .extern func_ov004_021f50b0
        .extern func_ov004_021f5860
        .extern func_ov004_021f5d64
        .extern func_ov004_021f7284
        .extern func_ov004_021f7914
        .extern func_ov004_021f85c0
        .extern func_ov004_021f8b00
        .extern func_ov004_021fdd38
        .extern func_ov004_021fed24
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .extern func_ov004_021ff92c
        .extern func_ov004_02200310
        .extern func_ov004_02200aa0
        .global func_ov004_021f17ec
        .arm
func_ov004_021f17ec:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    ldr r1, [r1]
    bl func_ov004_02200aa0
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    ldr r1, [r1, #0x3c]
    bl func_ov004_02200aa0
    mov r5, #0x0
    ldr r4, _LIT0
.L_60:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x18]
    bl func_ov004_02200310
    add r5, r5, #0x1
    cmp r5, #0x7
    blt .L_60
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x34]
    cmp r0, #0x0
    beq .L_94
    bl func_ov004_02200310
.L_94:
    bl func_ov004_021f7914
    mov r0, #0x0
    bl func_ov004_021feff8
    bl func_ov004_021e3bb8
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x40]
    cmp r0, #0xc
    beq .L_bc
    bl func_ov004_021e37f0
.L_bc:
    bl func_ov004_021f7284
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x8]
    bl func_ov004_021fdd38
    mov r5, #0x0
    ldr r4, _LIT0
.L_d8:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0xc]
    bl func_ov004_021fdd38
    add r5, r5, #0x1
    cmp r5, #0x2
    blt .L_d8
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e3b10
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x1d
    bl func_ov004_021ff834
    ldr r2, _LIT3
    mov r1, #0x0
    ldr r0, _LIT4
    str r1, [r2]
    str r1, [r0]
    ldr r3, _LIT5
    ldr r0, _LIT0
    ldrh r2, [r3]
    and r2, r2, #0x43
    orr r2, r2, #0xe10
    strh r2, [r3]
    ldr r0, [r0]
    ldrb r0, [r0, #0x40]
    cmp r0, #0xd
    addls pc, pc, r0, lsl #0x2
    b .L_2d0
    b .L_190
    b .L_190
    b .L_2d0
    b .L_2d0
    b .L_1ac
    b .L_1ac
    b .L_1ac
    b .L_2d0
    b .L_2d0
    b .L_1ac
    b .L_1ac
    b .L_1dc
    b .L_274
    b .L_288
.L_190:
    bl func_ov004_021e7908
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7944
    ldr r0, _LIT6
    bl func_ov004_021e7958
    b .L_2d0
.L_1ac:
    sub r4, r0, #0x4
    cmp r0, #0x9
    subcs r4, r4, #0x2
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7944
    mov r0, r4
    mov r1, #0x0
    bl func_ov004_021e7908
    ldr r0, _LIT7
    bl func_ov004_021e7958
    b .L_2d0
.L_1dc:
    bl func_ov004_021f8b00
    mov r4, r0
    add r0, r4, #0xf0
    bl func_02044328
    strb r0, [r4, #0xd0]
    ldrb r0, [r4, #0xf5]
    cmp r0, #0x0
    beq .L_234
    add r0, r4, #0xc0
    mov r1, #0x0
    mov r2, #0x4
    bl func_020945f4
    add r0, r4, #0xc4
    mov r1, #0x0
    mov r2, #0x4
    bl func_020945f4
    add r0, r4, #0xf0
    mov r1, #0x0
    mov r2, #0x4
    bl func_020945f4
    mov r0, #0x0
    strb r0, [r4, #0xd0]
.L_234:
    ldrb r0, [r4, #0xf6]
    cmp r0, #0x0
    beq .L_250
    add r0, r4, #0xc8
    mov r1, #0x0
    mov r2, #0x8
    bl func_020945f4
.L_250:
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7944
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7908
    ldr r0, _LIT8
    bl func_ov004_021e7958
    b .L_2d0
.L_274:
    mov r0, r1
    bl func_ov004_021e7944
    ldr r0, _LIT9
    bl func_ov004_021e7958
    b .L_2d0
.L_288:
    ldr r0, _LIT10
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_2b0
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT11
    bl func_ov004_021e7958
    b .L_2d0
.L_2b0:
    bl func_ov004_021f8b00
    ldrb r0, [r0, #0xf4]
    bl func_ov004_021f85c0
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT12
    bl func_ov004_021e7958
.L_2d0:
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293bd4
_LIT1: .word data_ov004_0220ad70
_LIT2: .word func_0208ff1c
_LIT3: .word 0x04000010
_LIT4: .word 0x04000018
_LIT5: .word 0x0400000c
_LIT6: .word func_ov004_021eeb2c
_LIT7: .word func_ov004_021ef8e4
_LIT8: .word func_ov004_021f5d64
_LIT9: .word func_ov004_021f2b4c
_LIT10: .word data_ov004_02293bc8
_LIT11: .word func_ov004_021f50b0
_LIT12: .word func_ov004_021f5860
