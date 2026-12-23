; func_ov004_021fa990 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939e8
        .global func_ov004_021fa990
        .arm
func_ov004_021fa990:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    ldr r1, _LIT0
    mov r5, #0x1
    ldr lr, [r1]
    ldrh r4, [lr, #0x2]
    mov ip, r5
    add r1, lr, #0x24
    mov r6, #0x1e
.L_20:
    mov r2, ip, lsl r5
    ands r2, r4, r2
    beq .L_a0
    sub r2, r5, #0x1
    mul r3, r2, r6
    ldrb r8, [r0]
    ldrb r7, [r1, r3]
    add r2, r1, r3
    cmp r8, r7
    bne .L_a0
    ldrb r8, [r0, #0x1]
    ldrb r7, [r2, #0x1]
    cmp r8, r7
    bne .L_a0
    ldrb r8, [r0, #0x2]
    ldrb r7, [r2, #0x2]
    cmp r8, r7
    bne .L_a0
    ldrb r8, [r0, #0x3]
    ldrb r7, [r2, #0x3]
    cmp r8, r7
    bne .L_a0
    ldrb r8, [r0, #0x4]
    ldrb r7, [r2, #0x4]
    cmp r8, r7
    bne .L_a0
    ldrb r7, [r0, #0x5]
    ldrb r2, [r2, #0x5]
    cmp r7, r2
    addeq r0, lr, r3
    ldreqh r0, [r0, #0x2a]
    ldmeqia sp!, {r4, r5, r6, r7, r8, pc}
.L_a0:
    add r2, r5, #0x1
    mov r2, r2, lsl #0x10
    mov r5, r2, lsr #0x10
    cmp r5, #0x2
    bcc .L_20
    mov r0, #0x0
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022939e8
