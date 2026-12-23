; func_ov004_021e7df8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938f4
        .extern func_020943b0
        .extern func_ov004_021fd2c4
        .extern func_ov004_021fd2d4
        .extern func_ov004_021fd31c
        .extern func_ov004_021ff6cc
        .extern func_ov004_0220084c
        .global func_ov004_021e7df8
        .arm
func_ov004_021e7df8:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    mov r4, r0
    bl func_ov004_021fd31c
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1e000
    ldrb r1, [r0, #0x2a0]
    cmp r1, #0x0
    beq .L_54
    ldrb r1, [r0, #0x2a1]
    cmp r1, #0x0
    bne .L_54
    ldr r1, [r0, #0x298]
    cmp r1, #0x0
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    mov r0, #0x0
    blx r1
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_54:
    add r0, sp, #0x0
    add r1, sp, #0x1
    bl func_ov004_021fd2d4
    ldrb r0, [sp]
    cmp r0, #0x1a
    bgt .L_ec
    cmp r0, #0x1a
    bge .L_200
    cmp r0, #0x14
    bgt .L_dc
    cmp r0, #0x0
    addge pc, pc, r0, lsl #0x2
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_114
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_244
    b .L_178
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_29c
    b .L_1bc
.L_dc:
    cmp r0, #0x17
    beq .L_1bc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_ec:
    cmp r0, #0x1d
    bgt .L_104
    cmp r0, #0x1d
    beq .L_200
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_104:
    cmp r0, #0x22
    beq .L_288
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_114:
    ldrb r0, [sp, #0x1]
    cmp r0, #0x0
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r1, [r1]
    add r4, r1, r0
    bl func_ov004_021fd2c4
    mov r1, r4
    mov r2, #0x16
    bl func_020943b0
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1e000
    ldr r1, [r0, #0x298]
    cmp r1, #0x0
    moveq r1, #0x1
    streqb r1, [r0, #0x2a0]
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    mov r0, #0x0
    blx r1
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_178:
    ldrb r0, [sp, #0x1]
    cmp r0, #0x0
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1e000
    ldr r1, [r0, #0x298]
    cmp r1, #0x0
    moveq r1, #0x1
    streqb r1, [r0, #0x2a0]
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    mov r0, #0x1
    blx r1
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_1bc:
    ldrb r0, [sp, #0x1]
    cmp r0, #0x0
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1e000
    ldr r1, [r0, #0x298]
    cmp r1, #0x0
    moveq r1, #0x1
    streqb r1, [r0, #0x2a0]
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    mov r0, #0x3
    blx r1
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_200:
    ldrb r0, [sp, #0x1]
    cmp r0, #0x0
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1e000
    ldr r1, [r0, #0x298]
    cmp r1, #0x0
    moveq r1, #0x1
    streqb r1, [r0, #0x2a0]
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    mov r0, #0x4
    blx r1
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_244:
    ldrb r0, [sp, #0x1]
    cmp r0, #0x0
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x1e000
    ldr r1, [r0, #0x298]
    cmp r1, #0x0
    moveq r1, #0x1
    streqb r1, [r0, #0x2a0]
    addeq sp, sp, #0x8
    ldmeqia sp!, {r4, pc}
    mov r0, #0x2
    blx r1
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_288:
    mov r1, r4
    mov r0, #0x0
    bl func_ov004_0220084c
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
.L_29c:
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938f4
_LIT1: .word 0x0001e280
