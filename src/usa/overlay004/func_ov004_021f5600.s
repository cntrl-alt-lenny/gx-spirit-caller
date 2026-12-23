; func_ov004_021f5600 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209548
        .extern data_ov004_022095c8
        .extern data_ov004_022095ca
        .extern data_ov004_022095cc
        .extern data_ov004_022095ce
        .extern data_ov004_02293998
        .extern data_ov004_0229399c
        .extern data_ov004_022939a0
        .extern func_ov004_021e3620
        .extern func_ov004_021e38ac
        .extern func_ov004_021e39e4
        .extern func_ov004_021e3c34
        .extern func_ov004_021e7684
        .extern func_ov004_021e76bc
        .extern func_ov004_021e7744
        .extern func_ov004_021f54b0
        .extern func_ov004_021f550c
        .extern func_ov004_021f88a0
        .global func_ov004_021f5600
        .arm
func_ov004_021f5600:
    stmdb sp!, {r4, r5, r6, lr}
    bl func_ov004_021f88a0
    ldr r1, _LIT0
    ldr r2, _LIT1
    ldrsb r3, [r1]
    mov r5, #0x0
    mov r4, r0
    cmp r3, #0x0
    moveq r0, #0x1
    strb r5, [r2]
    streqb r0, [r1]
    bl func_ov004_021e76bc
    cmp r0, #0x0
    beq .L_60
    ldr r0, _LIT2
    ldrsb r1, [r0]
    cmp r1, #0x2
    moveq r1, #0x0
    streqb r1, [r0]
    ldr r0, _LIT0
    ldrsb r1, [r0]
    cmp r1, #0x2
    moveq r1, #0x1
    streqb r1, [r0]
.L_60:
    bl func_ov004_021f550c
    bl func_ov004_021e3c34
    bl func_ov004_021e76bc
    mov r5, r0
    ldrb r1, [r4, #0xf4]
    mov r0, #0x32
    ldr r3, _LIT3
    add r2, r1, #0x1
    ldrsb r1, [r3, r5]
    bl func_ov004_021e3620
    mov r0, #0x1
    bl func_ov004_021e38ac
    mov r0, #0x1
    bl func_ov004_021e7684
    mov r6, r0
    mov r0, #0x1
    bl func_ov004_021e7684
    mov r5, r0
    mov r0, #0x1
    bl func_ov004_021e7684
    mov r4, r0
    mov r0, #0x1
    bl func_ov004_021e7684
    mov r3, r0
    ldr r1, _LIT4
    ldr r0, _LIT2
    add ip, r1, r6, lsl #0x5
    ldrsb lr, [r0]
    ldr r1, _LIT5
    ldr r0, _LIT6
    add r1, r1, r5, lsl #0x5
    add r2, r0, r4, lsl #0x5
    mov r5, lr, lsl #0x3
    ldrh r0, [r5, ip]
    ldrh r1, [r5, r1]
    ldrh r2, [r5, r2]
    ldr r4, _LIT7
    add r3, r4, r3, lsl #0x5
    ldrh r3, [r5, r3]
    bl func_ov004_021e39e4
    ldr r0, _LIT8
    bl func_ov004_021e7744
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293998
_LIT1: .word data_ov004_022939a0
_LIT2: .word data_ov004_0229399c
_LIT3: .word data_ov004_02209548
_LIT4: .word data_ov004_022095c8
_LIT5: .word data_ov004_022095cc
_LIT6: .word data_ov004_022095ca
_LIT7: .word data_ov004_022095ce
_LIT8: .word func_ov004_021f54b0
