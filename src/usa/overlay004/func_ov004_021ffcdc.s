; func_ov004_021ffcdc - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a34
        .extern data_ov004_02293a38
        .global func_ov004_021ffcdc
        .arm
func_ov004_021ffcdc:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrh r2, [r1]
    ldrh r1, [r0]
    ldr r4, _LIT2
    ldr r0, _LIT3
    ldr r5, [r4]
    orr r1, r2, r1
    eor r1, r1, r0
    and r0, r1, r0
    mov r0, r0, lsl #0x10
    ldrh r1, [r5, #0x30]
    mov r3, r0, lsr #0x10
    ldr ip, _LIT4
    eor r1, r1, r0, lsr #0x10
    and r1, r1, r0, lsr #0x10
    strh r1, [r5, #0x32]
    ldrh r2, [r5, #0x30]
    ldr r1, [r4]
    mov lr, #0x0
    eor r0, r2, r0, lsr #0x10
    and r0, r2, r0
    strh r0, [r1, #0x36]
    ldr r0, [r4]
    strh r3, [r0, #0x30]
    ldr r1, [r4]
    ldrh r0, [r1, #0x32]
    strh r0, [r1, #0x34]
    mov r0, lr
    mov r5, #0x28
    mov r2, #0x1
.L_84:
    mov r1, r2, lsl lr
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    ands r6, r3, r1
    streqb r0, [ip]
    beq .L_dc
    ldrb r6, [ip]
    add r6, r6, #0x1
    strb r6, [ip]
    ldrb r6, [ip]
    cmp r6, #0x28
    ldreq r7, [r4]
    ldreqh r6, [r7, #0x34]
    orreq r1, r6, r1
    streqh r1, [r7, #0x34]
    beq .L_dc
    cmp r6, #0x2f
    ldreq r7, [r4]
    ldreqh r6, [r7, #0x34]
    orreq r1, r6, r1
    streqh r1, [r7, #0x34]
    streqb r5, [ip]
.L_dc:
    add lr, lr, #0x1
    cmp lr, #0xe
    add ip, ip, #0x1
    blt .L_84
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word 0x04000130
_LIT1: .word 0x027fffa8
_LIT2: .word data_ov004_02293a34
_LIT3: .word 0x00002fff
_LIT4: .word data_ov004_02293a38
