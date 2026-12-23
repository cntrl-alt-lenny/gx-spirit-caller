; func_ov004_021fa0f4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209708
        .extern data_ov004_02209714
        .extern data_ov004_0220972c
        .extern data_ov004_0220977c
        .extern data_ov004_02209794
        .extern data_ov004_02209796
        .extern data_ov004_022097ac
        .extern data_ov004_022939e4
        .extern func_ov004_021fa068
        .extern func_ov004_021fdfc4
        .extern func_ov004_021ff2e4
        .extern func_ov004_021ff474
        .global func_ov004_021fa0f4
        .arm
func_ov004_021fa0f4:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    ldr r1, _LIT0
    mov sl, r0
    ldr r0, [r1]
    ldr r1, _LIT1
    ldrb r2, [r0, #0x1c]
    ldr r0, [r0]
    mov r3, sl
    mov r2, r2, lsl #0x2
    ldrh r2, [r1, r2]
    mvn r1, #0x0
    bl func_ov004_021fdfc4
    ldr r1, _LIT0
    ldr r0, _LIT2
    ldr r5, [r1]
    ldr r2, _LIT1
    ldrb r3, [r5, #0x1c]
    ldrh r1, [r0, #0x2]
    ldrh r4, [r0]
    mov r0, r3, lsl #0x2
    ldrh r2, [r2, r0]
    ldr r0, [r5, #0x4]
    add r3, sl, r1
    add r2, r4, r2
    mvn r1, #0x0
    bl func_ov004_021fdfc4
    ldr r0, _LIT0
    mov r1, sl
    ldr r0, [r0]
    ldr r0, [r0]
    bl func_ov004_021fa068
    ldr r0, _LIT0
    mov r1, sl
    ldr r0, [r0]
    ldr r0, [r0, #0x4]
    bl func_ov004_021fa068
    ldr r4, _LIT0
    ldr r8, _LIT3
    ldr r0, [r4]
    mov r9, #0x0
    ldrb r0, [r0, #0x1c]
    ldrb r1, [r8, r0]
    cmp r1, #0x0
    ble .L_130
    ldr r7, _LIT4
    ldr r5, _LIT5
    ldr fp, _LIT1
    mvn r6, #0x0
.L_c4:
    add r1, r7, r0, lsl #0x1
    ldrb ip, [r9, r1]
    add r2, r5, r0, lsl #0x3
    add r3, fp, r0, lsl #0x2
    add r0, r2, ip, lsl #0x2
    ldr r1, [r4]
    mov ip, ip, lsl #0x2
    ldrh r2, [ip, r2]
    ldrh r0, [r0, #0x2]
    add r1, r1, r9, lsl #0x2
    ldrh r3, [r3, #0x2]
    add ip, sl, r0
    ldr r0, [r1, #0x8]
    mov r1, r6
    sub r3, ip, r3
    bl func_ov004_021fdfc4
    ldr r0, [r4]
    mov r1, sl
    add r0, r0, r9, lsl #0x2
    ldr r0, [r0, #0x8]
    bl func_ov004_021fa068
    ldr r0, [r4]
    add r9, r9, #0x1
    ldrb r0, [r0, #0x1c]
    ldrb r1, [r8, r0]
    cmp r9, r1
    blt .L_c4
.L_130:
    and r1, sl, #0xff
    cmp r1, #0xc0
    movge r3, #0x0
    movge r1, r3
    ldrlt r2, _LIT6
    movlt r3, r0, lsl #0x2
    ldrlth r2, [r2, r3]
    mov r5, r0, lsl #0x2
    add r4, sp, #0x4
    addlt r3, r1, r2
    ldr r2, _LIT1
    cmp r3, #0xc0
    ldrh r0, [r2, r5]
    ldr r2, _LIT7
    movgt r3, #0xc0
    str r4, [sp]
    ldrh r2, [r2, r5]
    add r2, r0, r2
    bl func_ov004_021ff2e4
    mov r0, #0x0
    mov r2, r4
    mov r1, r0
    bl func_ov004_021ff474
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_022939e4
_LIT1: .word data_ov004_0220977c
_LIT2: .word data_ov004_02209708
_LIT3: .word data_ov004_02209714
_LIT4: .word data_ov004_0220972c
_LIT5: .word data_ov004_022097ac
_LIT6: .word data_ov004_02209796
_LIT7: .word data_ov004_02209794
