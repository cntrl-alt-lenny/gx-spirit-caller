; func_ov004_021e3100 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208d0c
        .extern data_ov004_02208d10
        .extern data_ov004_02208d18
        .extern data_ov004_02208d1a
        .extern data_ov004_02208d20
        .extern data_ov004_02208d30
        .extern data_ov004_02293868
        .extern func_ov004_021e2f14
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe218
        .extern func_ov004_021fe5c8
        .extern func_ov004_021ff2b0
        .extern func_ov004_021ff9f0
        .extern func_ov004_02200900
        .global func_ov004_021e3100
        .arm
func_ov004_021e3100:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    sub sp, sp, #0x8
    ldr r8, _LIT0
    ldr r1, _LIT1
    ldr r3, [r8]
    ldrb r2, [r3, #0x17]
    ldrb r0, [r3, #0x18]
    ldrb r7, [r1, r2]
    cmp r0, #0x0
    bne .L_158
    ldrsb r1, [r3, #0x16]
    mvn r0, #0x0
    cmp r1, r0
    addne sp, sp, #0x8
    ldmneia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
    cmp r7, #0x0
    mov r6, #0x0
    ble .L_158
    ldr r5, _LIT2
    ldr r4, _LIT3
    ldr sl, _LIT4
    add r9, sp, #0x0
.L_58:
    ldr r0, [r8]
    mov r1, sl
    ldrb r0, [r0, #0x17]
    mov r2, r9
    add r0, r4, r0, lsl #0x1
    ldrb r0, [r6, r0]
    add r0, r5, r0, lsl #0x2
    bl func_ov004_021ff2b0
    mov r0, r9
    bl func_ov004_021ff9f0
    cmp r0, #0x0
    beq .L_14c
    ldr r0, _LIT0
    ldr r3, [r0]
    ldr r0, [r3, #0x10]
    cmp r0, #0x0
    bne .L_158
    ldrb r2, [r3, #0x17]
    ldr r1, _LIT5
    ldr r0, [r3, r6, lsl #0x2]
    add r1, r1, r2, lsl #0x1
    ldrb r2, [r6, r1]
    mov r1, #0x0
    add r4, r2, #0x1
    bl func_ov004_021fe218
    mov r2, r0
    mov r1, r4
    mov r0, #0x0
    bl func_ov004_021fe5c8
    ldr r0, _LIT0
    ldr r1, _LIT3
    ldr r0, [r0]
    ldr r2, _LIT2
    ldrb r4, [r0, #0x17]
    ldr r3, _LIT6
    ldr r0, [r0, r6, lsl #0x2]
    add r1, r1, r4, lsl #0x1
    ldrb r4, [r6, r1]
    mvn r1, #0x0
    mov r4, r4, lsl #0x2
    ldrh r2, [r2, r4]
    ldrh r3, [r3, r4]
    bl func_ov004_021fdfc4
    ldr r0, _LIT0
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x1
    ldr r0, [r0, r6, lsl #0x2]
    bl func_ov004_021fdf50
    mov r0, #0x0
    ldr r1, _LIT7
    mov r2, r0
    mov r3, #0x6e
    bl func_ov004_02200900
    ldr r1, _LIT0
    add sp, sp, #0x8
    ldr r2, [r1]
    str r0, [r2, #0x10]
    ldr r0, [r1]
    strb r6, [r0, #0x16]
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
.L_14c:
    add r6, r6, #0x1
    cmp r6, r7
    blt .L_58
.L_158:
    ldr r0, _LIT0
    mvn r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x16]
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293868
_LIT1: .word data_ov004_02208d10
_LIT2: .word data_ov004_02208d18
_LIT3: .word data_ov004_02208d30
_LIT4: .word data_ov004_02208d0c
_LIT5: .word data_ov004_02208d20
_LIT6: .word data_ov004_02208d1a
_LIT7: .word func_ov004_021e2f14
