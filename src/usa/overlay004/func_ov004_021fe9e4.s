; func_ov004_021fe9e4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022097e0
        .extern data_ov004_02293a20
        .extern func_0208e2f4
        .extern func_ov004_021fe8ac
        .extern func_ov004_02200900
        .global func_ov004_021fe9e4
        .arm
func_ov004_021fe9e4:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x8
    ldr r4, _LIT0
    mov r5, r0
    ldrb r0, [r4, #0x3]
    ldrb r6, [r4]
    ldrb lr, [r4, #0x1]
    strb r0, [sp, #0x3]
    cmp r1, #0x1
    ldreq r0, _LIT1
    ldrb ip, [r4, #0x2]
    strb r6, [sp]
    ldreq r6, [r0]
    ldrne r0, _LIT1
    strb lr, [sp, #0x1]
    ldrne r0, [r0]
    strb ip, [sp, #0x2]
    addne r6, r0, #0xc
    ldrb r0, [r6, #0x9]
    mov r4, r3
    cmp r0, #0x0
    addne sp, sp, #0x8
    movne r0, #0x0
    ldmneia sp!, {r4, r5, r6, pc}
    cmp r1, #0x1
    bne .L_80
    add r0, sp, #0x0
    mov r1, r2
    ldrsb r2, [r0, r5]
    ldr r0, _LIT2
    bl func_0208e2f4
    b .L_94
.L_80:
    add r0, sp, #0x0
    mov r1, r2
    ldrsb r2, [r0, r5]
    ldr r0, _LIT3
    bl func_0208e2f4
.L_94:
    ldr r1, _LIT4
    mov r2, r6
    mov r0, #0x1
    mov r3, #0xc8
    bl func_ov004_02200900
    str r0, [r6]
    mov r0, #0x0
    strh r0, [r6, #0x4]
    strb r5, [r6, #0x8]
    strh r4, [r6, #0x6]
    mov r0, #0x1
    strb r0, [r6, #0x9]
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_022097e0
_LIT1: .word data_ov004_02293a20
_LIT2: .word 0x04001050
_LIT3: .word 0x04000050
_LIT4: .word func_ov004_021fe8ac
