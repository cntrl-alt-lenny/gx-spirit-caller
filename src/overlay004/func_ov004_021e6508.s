; func_ov004_021e6508 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022092f8
        .extern data_ov004_02209300
        .extern data_ov004_02209308
        .extern data_ov004_02209318
        .extern data_ov004_02209320
        .extern data_ov004_02209350
        .extern data_ov004_02293b20
        .extern func_ov004_021fe224
        .extern func_ov004_021fe3b8
        .extern func_ov004_021feddc
        .global func_ov004_021e6508
        .arm
func_ov004_021e6508:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x1c
    ldr r3, _LIT0
    ldr r9, _LIT1
    ldrb r5, [r3, #0x3]
    ldrb r8, [r3]
    ldrb r7, [r3, #0x1]
    strb r5, [sp, #0xb]
    mov r5, r0
    mov r0, #0x3
    mul r0, r5, r0
    ldrb r6, [r3, #0x2]
    ldrb ip, [r3, #0x4]
    ldr r2, _LIT2
    strb r8, [sp, #0x8]
    strb r7, [sp, #0x9]
    strb r6, [sp, #0xa]
    strb ip, [sp, #0xc]
    ldrb r4, [r9]
    ldrb r3, [r9, #0x1]
    ldrb fp, [r9, #0x2]
    ldrb sl, [r9, #0x3]
    ldrb r9, [r9, #0x4]
    ldrb lr, [r2]
    ldrb r8, [r2, #0x1]
    ldrb r7, [r2, #0x2]
    ldrb r6, [r2, #0x3]
    ldrb r2, [r2, #0x4]
    strb r4, [sp, #0xd]
    add ip, sp, #0x8
    str r0, [sp, #0x4]
    ldrb r0, [ip, r5]
    strb r3, [sp, #0xe]
    strb r2, [sp, #0x16]
    mov r4, r1
    ldr r3, [sp, #0x4]
    strb fp, [sp, #0xf]
    strb sl, [sp, #0x10]
    strb r9, [sp, #0x11]
    strb lr, [sp, #0x12]
    strb r8, [sp, #0x13]
    strb r7, [sp, #0x14]
    strb r6, [sp, #0x15]
    cmp r0, #0x0
    mov r2, #0x0
    ble .L_12c
    and r1, r4, #0xff
    add r0, ip, r5
    ldr r6, _LIT3
    ldr r7, _LIT4
    ldr fp, _LIT5
    ldr ip, _LIT6
    ldr lr, _LIT7
.L_d4:
    ldr r8, [r6]
    mov r9, r3, lsl #0x2
    add r8, r8, r3, lsl #0x2
    ldr r8, [r8, #0x10]
    add r2, r2, #0x1
    ldr sl, [r8]
    and sl, sl, fp
    str sl, [r8]
    ldrh r8, [r7, r9]
    ldr r9, [r6]
    add r9, r9, r3, lsl #0x2
    ldr r9, [r9, #0x10]
    and r8, r8, ip
    ldr sl, [r9]
    add r3, r3, #0x1
    and sl, sl, lr
    orr sl, sl, r1
    orr r8, sl, r8, lsl #0x10
    str r8, [r9]
    ldrb r8, [r0]
    cmp r2, r8
    blt .L_d4
.L_12c:
    cmp r5, #0x4
    bge .L_168
    ldr r0, _LIT3
    mov r2, #0x2
    ldr r3, [r0]
    ldr r0, [sp, #0x4]
    str r2, [sp]
    ldr r1, _LIT4
    mov r0, r0, lsl #0x2
    ldrh r1, [r1, r0]
    add r2, r3, r5, lsl #0x2
    ldr r0, [r3, r5, lsl #0x2]
    ldr r3, [r2, #0x48]
    mov r2, r4
    bl func_ov004_021feddc
.L_168:
    add r3, sp, #0xd
    ldrb r1, [r3, r5]
    mov r0, #0x0
    cmp r1, #0x0
    ble .L_1ec
    and r2, r4, #0xff
    add r1, r3, r5
    ldr r8, _LIT3
    ldr r9, _LIT8
    ldr r3, _LIT5
    ldr r6, _LIT6
    ldr r7, _LIT7
.L_198:
    ldr sl, [r8]
    mov fp, r0, lsl #0x2
    add sl, sl, r0, lsl #0x2
    ldr sl, [sl, #0x38]
    ldr ip, [sl]
    and ip, ip, r3
    str ip, [sl]
    ldr ip, [r8]
    ldrh sl, [r9, fp]
    add fp, ip, r0, lsl #0x2
    ldr fp, [fp, #0x38]
    and sl, sl, r6
    ldr ip, [fp]
    add r0, r0, #0x1
    and ip, ip, r7
    orr ip, ip, r2
    orr sl, ip, sl, lsl #0x10
    str sl, [fp]
    ldrb sl, [r1]
    cmp r0, sl
    blt .L_198
.L_1ec:
    add r1, sp, #0x12
    ldrb r0, [r1, r5]
    mov r8, #0x0
    cmp r0, #0x0
    addle sp, sp, #0x1c
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    add r9, r1, r5
    ldr sl, _LIT3
    ldr r5, _LIT9
    mov r6, r8
    mvn r7, #0x0
.L_218:
    ldr r0, [sl]
    mov r1, r7
    add r0, r0, r8, lsl #0x2
    ldr r0, [r0, #0x40]
    mov r2, r6
    mov r3, r6
    bl func_ov004_021fe3b8
    ldr r0, [sl]
    mov r1, r8, lsl #0x2
    add r0, r0, r8, lsl #0x2
    ldrh r2, [r5, r1]
    ldr r0, [r0, #0x40]
    mov r1, r7
    mov r3, r4
    bl func_ov004_021fe224
    ldrb r0, [r9]
    add r8, r8, #0x1
    cmp r8, r0
    blt .L_218
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02209300
_LIT1: .word data_ov004_02209308
_LIT2: .word data_ov004_022092f8
_LIT3: .word data_ov004_02293b20
_LIT4: .word data_ov004_02209350
_LIT5: .word 0xc1fffcff
_LIT6: .word 0x000001ff
_LIT7: .word 0xfe00ff00
_LIT8: .word data_ov004_02209318
_LIT9: .word data_ov004_02209320
