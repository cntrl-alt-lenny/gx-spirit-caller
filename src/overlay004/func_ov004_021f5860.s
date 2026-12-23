; func_ov004_021f5860 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022097a8
        .extern data_ov004_02209828
        .extern data_ov004_0220982a
        .extern data_ov004_0220982c
        .extern data_ov004_0220982e
        .extern data_ov004_02293bf8
        .extern data_ov004_02293bfc
        .extern data_ov004_02293c00
        .extern func_ov004_021e3834
        .extern func_ov004_021e3ac0
        .extern func_ov004_021e3bf8
        .extern func_ov004_021e3e48
        .extern func_ov004_021e7898
        .extern func_ov004_021e78d0
        .extern func_ov004_021e7958
        .extern func_ov004_021f5710
        .extern func_ov004_021f576c
        .extern func_ov004_021f8b00
        .global func_ov004_021f5860
        .arm
func_ov004_021f5860:
    stmdb sp!, {r4, r5, r6, lr}
    bl func_ov004_021f8b00
    ldr r1, _LIT0
    ldr r2, _LIT1
    ldrsb r3, [r1]
    mov r5, #0x0
    mov r4, r0
    cmp r3, #0x0
    moveq r0, #0x1
    strb r5, [r2]
    streqb r0, [r1]
    bl func_ov004_021e78d0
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
    bl func_ov004_021f576c
    bl func_ov004_021e3e48
    bl func_ov004_021e78d0
    mov r5, r0
    ldrb r1, [r4, #0xf4]
    mov r0, #0x32
    ldr r3, _LIT3
    add r2, r1, #0x1
    ldrsb r1, [r3, r5]
    bl func_ov004_021e3834
    mov r0, #0x1
    bl func_ov004_021e3ac0
    mov r0, #0x1
    bl func_ov004_021e7898
    mov r6, r0
    mov r0, #0x1
    bl func_ov004_021e7898
    mov r5, r0
    mov r0, #0x1
    bl func_ov004_021e7898
    mov r4, r0
    mov r0, #0x1
    bl func_ov004_021e7898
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
    bl func_ov004_021e3bf8
    ldr r0, _LIT8
    bl func_ov004_021e7958
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293bf8
_LIT1: .word data_ov004_02293c00
_LIT2: .word data_ov004_02293bfc
_LIT3: .word data_ov004_022097a8
_LIT4: .word data_ov004_02209828
_LIT5: .word data_ov004_0220982c
_LIT6: .word data_ov004_0220982a
_LIT7: .word data_ov004_0220982e
_LIT8: .word func_ov004_021f5710
