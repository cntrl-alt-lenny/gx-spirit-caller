; func_ov004_021fe2b0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a14
        .extern func_020904f4
        .extern func_0209053c
        .extern func_02093b08
        .extern func_ov004_021fe6b4
        .extern func_ov004_021fffc4
        .global func_ov004_021fe2b0
        .arm
func_ov004_021fe2b0:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x4
    mov r9, r0
    mov r0, #0x228
    mul r7, r9, r0
    ldr r0, _LIT0
    mov r5, r1
    ldr r0, [r0]
    mov r6, r2
    add r0, r0, r7
    ldr r0, [r0, #0x224]
    bl func_ov004_021fe6b4
    mov r4, r0
    mov r0, #0x1
    bl func_020904f4
    mov r8, r0
    cmp r6, #0x0
    beq .L_d0
    ldr r1, _LIT0
    mov r0, #0x228
    ldr r2, [r1]
    mla r0, r9, r0, r2
    add r6, r0, #0x200
    add r0, r0, #0x210
    cmp r6, r0
    beq .L_b0
    mov r1, r5, lsl #0x3
    add r0, r2, r7
    add r2, r0, #0x210
.L_74:
    ldrb r9, [r6, #0xc]
    ldr r0, [r6, #0x4]
    ldr ip, [r6, #0x8]
    ldr r3, [r0, #0x8]
    add ip, ip, r9, lsl #0x3
    add r9, ip, r1
    cmp r9, r3
    bhi .L_a4
    mov r1, r4
    str ip, [r4, #0x8]
    bl func_ov004_021fffc4
    b .L_b0
.L_a4:
    mov r6, r0
    cmp r0, r2
    bne .L_74
.L_b0:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, r7
    add r0, r0, #0x210
    cmp r6, r0
    bne .L_158
    bl func_02093b08
    b .L_158
.L_d0:
    ldr r1, _LIT0
    mov r0, #0x228
    ldr r1, [r1]
    mla r0, r9, r0, r1
    add r6, r0, #0x210
    add r0, r0, #0x200
    cmp r6, r0
    beq .L_13c
    mov r0, r5, lsl #0x3
    add r1, r1, r7
    add r1, r1, #0x200
.L_fc:
    ldr ip, [r6]
    ldr r9, [r6, #0x8]
    ldrb r2, [ip, #0xc]
    ldr r3, [ip, #0x8]
    sub r9, r9, r0
    add r2, r3, r2, lsl #0x3
    cmp r9, r2
    bcc .L_130
    mov r0, r6
    mov r1, r4
    str r9, [r4, #0x8]
    bl func_ov004_021fffc4
    b .L_13c
.L_130:
    mov r6, ip
    cmp ip, r1
    bne .L_fc
.L_13c:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, r7
    add r0, r0, #0x200
    cmp r6, r0
    bne .L_158
    bl func_02093b08
.L_158:
    mov r0, r8
    bl func_0209053c
    mov r0, r4
    strb r5, [r4, #0xc]
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word data_ov004_02293a14
