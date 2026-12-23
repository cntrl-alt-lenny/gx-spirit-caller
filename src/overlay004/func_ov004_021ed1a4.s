; func_ov004_021ed1a4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bac
        .extern data_ov004_02293bb4
        .extern func_ov004_021e3650
        .extern func_ov004_021e37f0
        .extern func_ov004_021e3bb8
        .extern func_ov004_021e7908
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021eeb2c
        .extern func_ov004_021f423c
        .extern func_ov004_021f5860
        .extern func_ov004_021f6318
        .extern func_ov004_021f7284
        .extern func_ov004_021f7914
        .extern func_ov004_021f7f0c
        .extern func_ov004_021f85c0
        .extern func_ov004_021f8aa0
        .extern func_ov004_021f8b00
        .extern func_ov004_021fdd38
        .extern func_ov004_021fed24
        .extern func_ov004_021ff024
        .extern func_ov004_021ff834
        .extern func_ov004_021ff92c
        .extern func_ov004_02200310
        .extern func_ov004_02200aa0
        .global func_ov004_021ed1a4
        .arm
func_ov004_021ed1a4:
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
    bl func_ov004_021e3650
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, pc}
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    ldr r1, [r1, #0x3c]
    bl func_ov004_02200aa0
    mov r5, #0x0
    ldr r4, _LIT0
.L_5c:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x10]
    cmp r0, #0x0
    beq .L_74
    bl func_ov004_02200310
.L_74:
    ldr r0, [r4]
    add r0, r0, r5, lsl #0x2
    ldr r0, [r0, #0x24]
    cmp r0, #0x0
    beq .L_8c
    bl func_ov004_02200310
.L_8c:
    add r5, r5, #0x1
    cmp r5, #0x5
    blt .L_5c
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0xc]
    bl func_ov004_021ff024
    bl func_ov004_021f7914
    bl func_ov004_021e3bb8
    bl func_ov004_021e37f0
    bl func_ov004_021f7284
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x4]
    bl func_ov004_021fdd38
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x8]
    bl func_ov004_021fdd38
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x1d
    bl func_ov004_021ff834
    mov r2, #0x0
    ldr r1, _LIT1
    ldr r0, _LIT2
    str r2, [r1]
    str r2, [r0]
    ldr r0, _LIT0
    ldr r2, [r0]
    ldrb r0, [r2, #0x54]
    cmp r0, #0x0
    bne .L_140
    bl func_ov004_021f7f0c
    bl func_ov004_021f8b00
    ldrb r0, [r0, #0xf4]
    bl func_ov004_021f85c0
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7944
    ldr r0, _LIT3
    bl func_ov004_021e7958
    b .L_1f4
.L_140:
    ldr r0, _LIT4
    ldrb r0, [r0]
    cmp r0, #0x4
    bne .L_16c
    bl func_ov004_021f7f0c
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT5
    bl func_ov004_021e7958
    b .L_1f4
.L_16c:
    ldrb r1, [r2, #0x52]
    ldr r2, [r2]
    mov r0, #0x2a
    mla r0, r1, r0, r2
    bl func_ov004_021f8aa0
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7944
    ldr r1, _LIT0
    mov r0, #0x2a
    ldr r2, [r1]
    ldrb r1, [r2, #0x52]
    ldr r2, [r2]
    mla r0, r1, r0, r2
    ldrb r0, [r0, #0x28]
    cmp r0, #0x0
    beq .L_1d4
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021e7908
    ldr r0, _LIT6
    bl func_ov004_021e7958
    b .L_1f4
.L_1d4:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7908
    ldr r0, _LIT7
    bl func_ov004_021e7958
.L_1f4:
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293bb4
_LIT1: .word 0x04000010
_LIT2: .word 0x04000018
_LIT3: .word func_ov004_021f5860
_LIT4: .word data_ov004_02293bac
_LIT5: .word func_ov004_021f423c
_LIT6: .word func_ov004_021eeb2c
_LIT7: .word func_ov004_021f6318
