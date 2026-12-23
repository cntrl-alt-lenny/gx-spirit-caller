; func_ov004_021e162c - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220a0e0
        .extern data_ov004_0220a1a4
        .extern data_ov004_022923b4
        .extern data_ov004_022923bc
        .extern func_020a734c
        .extern func_ov004_021df160
        .extern func_ov004_021e1748
        .global func_ov004_021e162c
        .thumb
func_ov004_021e162c:
    push {r4, lr}
    sub sp, #0x50
    add r4, r0, #0x0
    add r2, r4, #0x0
    add r2, #0xc
    ldr r1, _LIT0
    ldrb r0, [r1]
    strb r0, [r4, #0xc]
    ldrb r0, [r1, #0x1]
    strb r0, [r2, #0x1]
    ldrb r0, [r1, #0x2]
    strb r0, [r2, #0x2]
    ldrb r0, [r1, #0x3]
    strb r0, [r2, #0x3]
    add r1, sp, #0x0
    ldr r0, _LIT1
    ldrb r2, [r0]
    strb r2, [r1]
    ldrb r2, [r0, #0x1]
    strb r2, [r1, #0x1]
    ldrb r2, [r0, #0x2]
    strb r2, [r1, #0x2]
    ldrb r2, [r0, #0x3]
    strb r2, [r1, #0x3]
    ldrb r2, [r0, #0x4]
    strb r2, [r1, #0x4]
    ldrb r0, [r0, #0x5]
    strb r0, [r1, #0x5]
    add r1, sp, #0x0
    ldrb r2, [r1]
    mov r0, #0xfd
    and r2, r0
    strb r2, [r1]
    add r0, sp, #0x4
    add r0, #0x2
    bl func_ov004_021e1748
    ldr r0, _LIT2
    add r1, sp, #0x4
    add r1, #0x2
    ldrb r2, [r1]
    strb r2, [r0]
    ldrb r2, [r1, #0x1]
    strb r2, [r0, #0x1]
    ldrb r2, [r1, #0x2]
    strb r2, [r0, #0x2]
    ldrb r2, [r1, #0x3]
    strb r2, [r0, #0x3]
    ldrb r2, [r1, #0x4]
    strb r2, [r0, #0x4]
    ldrb r2, [r1, #0x5]
    strb r2, [r0, #0x5]
    add r0, sp, #0x0
    mov r2, #0x6
    bl func_020a734c
    cmp r0, #0x0
    bgt .L_ae
    add r1, sp, #0x4
    add r1, #0x2
    ldrb r0, [r1]
    strb r0, [r4]
    ldrb r0, [r1, #0x1]
    strb r0, [r4, #0x1]
    ldrb r0, [r1, #0x2]
    strb r0, [r4, #0x2]
    ldrb r0, [r1, #0x3]
    strb r0, [r4, #0x3]
    ldrb r0, [r1, #0x4]
    strb r0, [r4, #0x4]
    ldrb r0, [r1, #0x5]
    strb r0, [r4, #0x5]
    add r1, r4, #0x6
    add r0, sp, #0x0
    ldrb r2, [r0]
    strb r2, [r4, #0x6]
    ldrb r2, [r0, #0x1]
    strb r2, [r1, #0x1]
    ldrb r2, [r0, #0x2]
    strb r2, [r1, #0x2]
    ldrb r2, [r0, #0x3]
    strb r2, [r1, #0x3]
    ldrb r2, [r0, #0x4]
    strb r2, [r1, #0x4]
    ldrb r0, [r0, #0x5]
    strb r0, [r1, #0x5]
    b .L_e6
.L_ae:
    add r1, sp, #0x0
    ldrb r0, [r1]
    strb r0, [r4]
    ldrb r0, [r1, #0x1]
    strb r0, [r4, #0x1]
    ldrb r0, [r1, #0x2]
    strb r0, [r4, #0x2]
    ldrb r0, [r1, #0x3]
    strb r0, [r4, #0x3]
    ldrb r0, [r1, #0x4]
    strb r0, [r4, #0x4]
    ldrb r0, [r1, #0x5]
    strb r0, [r4, #0x5]
    add r1, r4, #0x6
    add r0, sp, #0x4
    add r0, #0x2
    ldrb r2, [r0]
    strb r2, [r4, #0x6]
    ldrb r2, [r0, #0x1]
    strb r2, [r1, #0x1]
    ldrb r2, [r0, #0x2]
    strb r2, [r1, #0x2]
    ldrb r2, [r0, #0x3]
    strb r2, [r1, #0x3]
    ldrb r2, [r0, #0x4]
    strb r2, [r1, #0x4]
    ldrb r0, [r0, #0x5]
    strb r0, [r1, #0x5]
.L_e6:
    ldr r0, _LIT3
    ldr r0, [r0]
    cmp r0, #0x0
    beq .L_100
    add r0, sp, #0xc
    add r1, sp, #0x4
    add r1, #0x2
    bl func_ov004_021df160
    add r0, sp, #0x2c
    add r1, sp, #0x0
    bl func_ov004_021df160
.L_100:
    mov r0, #0x1
    add sp, #0x50
    pop {r4}
    pop {r3}
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_0220a1a4
_LIT1: .word data_ov004_022923bc
_LIT2: .word data_ov004_022923b4
_LIT3: .word data_ov004_0220a0e0
