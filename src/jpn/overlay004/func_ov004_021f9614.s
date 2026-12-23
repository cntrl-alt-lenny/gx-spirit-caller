; func_ov004_021f9614 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022096b0
        .extern data_ov004_022939e0
        .extern func_02092fc8
        .extern func_020a734c
        .extern func_ov004_0220084c
        .global func_ov004_021f9614
        .arm
func_ov004_021f9614:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x4
    str r0, [sp]
    bl func_02092fc8
    ldr r2, _LIT0
    ldr r3, _LIT1
    ldr fp, [r2]
    mov r8, #0x0
    add r2, fp, #0x1000
    ldr r4, [r2, #0xb78]
    ldr r2, [r2, #0xb7c]
    adds r3, r4, r3
    adc r2, r2, #0x0
    cmp r1, r2
    cmpeq r0, r3
    addcc sp, sp, #0x4
    ldmccia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    mov r9, r8
    mov sl, r8
    mov r6, fp
    add r7, fp, #0x1300
    mov r4, #0x1
    mov r5, #0x6
.L_5c:
    ldr r1, _LIT2
    mov r0, r7
    mov r2, r5
    bl func_020a734c
    cmp r0, #0x0
    beq .L_88
    add r0, r6, #0x1000
    ldrb r0, [r0, #0x306]
    cmp r0, #0x0
    movne r9, r4
    moveq r8, r4
.L_88:
    add sl, sl, #0x1
    cmp sl, #0x10
    add r7, r7, #0x7
    add r6, r6, #0x7
    blt .L_5c
    cmp r9, #0x0
    beq .L_c8
    cmp r8, #0x0
    beq .L_c8
    add r0, fp, #0x1000
    ldr r1, [r0, #0x370]
    cmp r1, #0x0
    beq .L_10c
    mov r0, #0x2
    blx r1
    b .L_10c
.L_c8:
    cmp r9, #0x0
    beq .L_ec
    add r0, fp, #0x1000
    ldr r1, [r0, #0x370]
    cmp r1, #0x0
    beq .L_10c
    mov r0, #0x1
    blx r1
    b .L_10c
.L_ec:
    cmp r8, #0x0
    bne .L_10c
    add r0, fp, #0x1000
    ldr r1, [r0, #0x370]
    cmp r1, #0x0
    beq .L_10c
    mov r0, #0x0
    blx r1
.L_10c:
    ldr r3, _LIT0
    mov r0, #0x0
    ldr r2, [r3]
    ldr r1, [sp]
    add r2, r2, #0x1000
    str r0, [r2, #0xb80]
    ldr r2, [r3]
    mov r3, #0x1
    add r2, r2, #0x1000
    strb r3, [r2, #0xb86]
    bl func_ov004_0220084c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_022939e0
_LIT1: .word 0x0017f898
_LIT2: .word data_ov004_022096b0
