; func_ov004_021ee764 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bb8
        .extern func_ov004_021e5b80
        .extern func_ov004_021e5b94
        .extern func_ov004_021e5ba8
        .extern func_ov004_021e7958
        .extern func_ov004_021ee0e4
        .extern func_ov004_021ee398
        .extern func_ov004_021ee414
        .extern func_ov004_021ee73c
        .extern func_ov004_021f8be8
        .global func_ov004_021ee764
        .arm
func_ov004_021ee764:
    stmdb sp!, {r4, lr}
    bl func_ov004_021e5ba8
    mov r4, r0
    cmp r4, #0x83
    bgt .L_44
    cmp r4, #0x80
    blt .L_38
    cmp r4, #0x80
    beq .L_50
    cmp r4, #0x82
    beq .L_b4
    cmp r4, #0x83
    beq .L_d8
    b .L_144
.L_38:
    cmp r4, #0x0
    beq .L_1a8
    b .L_144
.L_44:
    ldr r0, _LIT0
    cmp r4, r0
    b .L_144
.L_50:
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x29]
    cmp r0, #0x0
    beq .L_1a8
    mov r0, #0x3
    bl func_ov004_021f8be8
    ldr r1, _LIT1
    mov r0, #0x0
    ldr r3, [r1]
    ldrb r2, [r3, #0x29]
    sub r2, r2, #0x1
    strb r2, [r3, #0x29]
    ldr r3, [r1]
    ldrb r2, [r3, #0x29]
    add r2, r3, r2
    strb r0, [r2, #0x8]
    ldr r1, [r1]
    ldrb r1, [r1, #0x29]
    cmp r1, #0x0
    bne .L_a8
    bl func_ov004_021e5b94
.L_a8:
    mov r0, #0x1
    bl func_ov004_021e5b80
    b .L_1a8
.L_b4:
    mov r0, #0x7
    bl func_ov004_021f8be8
    ldr r1, _LIT1
    ldr r0, _LIT2
    ldr r1, [r1]
    mov r2, #0x0
    strb r2, [r1, #0x2a]
    bl func_ov004_021e7958
    ldmia sp!, {r4, pc}
.L_d8:
    bl func_ov004_021ee0e4
    cmp r0, #0x0
    beq .L_100
    mov r0, #0x6
    bl func_ov004_021f8be8
    ldr r0, _LIT1
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x2a]
    b .L_118
.L_100:
    ldr r0, _LIT1
    mov r2, #0x2
    ldr r1, [r0]
    mov r0, #0x9
    strb r2, [r1, #0x2a]
    bl func_ov004_021f8be8
.L_118:
    ldr r0, _LIT1
    ldr r1, _LIT3
    ldr r2, [r0]
    ldr r0, _LIT2
    ldr r3, [r2, #0x4]
    ldr r2, [r3]
    and r1, r2, r1
    orr r1, r1, #0x200
    str r1, [r3]
    bl func_ov004_021e7958
    ldmia sp!, {r4, pc}
.L_144:
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x29]
    cmp r0, #0x20
    beq .L_1a8
    mov r0, #0x1
    bl func_ov004_021f8be8
    ldr r1, _LIT1
    mov r0, #0x1
    ldr r3, [r1]
    ldrb r2, [r3, #0x29]
    add r2, r3, r2
    strb r4, [r2, #0x8]
    ldr r2, [r1]
    ldrb r1, [r2, #0x29]
    add r1, r1, #0x1
    strb r1, [r2, #0x29]
    bl func_ov004_021e5b94
    ldr r0, _LIT1
    ldr r0, [r0]
    ldrb r0, [r0, #0x29]
    cmp r0, #0x20
    bne .L_1a8
    mov r0, #0x0
    bl func_ov004_021e5b80
.L_1a8:
    bl func_ov004_021ee414
    bl func_ov004_021ee398
    ldmia sp!, {r4, pc}
_LIT0: .word 0x0000e01d
_LIT1: .word data_ov004_02293bb8
_LIT2: .word func_ov004_021ee73c
_LIT3: .word 0xc1fffcff
