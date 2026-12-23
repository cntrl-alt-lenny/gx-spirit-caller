; func_ov004_021f1c84 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022093c0
        .extern data_ov004_02293974
        .extern func_ov004_021e7744
        .extern func_ov004_021eff6c
        .extern func_ov004_021effb8
        .extern func_ov004_021f0174
        .extern func_ov004_021f0930
        .extern func_ov004_021f0c04
        .extern func_ov004_021f1020
        .extern func_ov004_021f1144
        .extern func_ov004_021f18f8
        .extern func_ov004_021f1bd4
        .extern func_ov004_021f1c0c
        .extern func_ov004_021f7650
        .extern func_ov004_021f8988
        .extern func_ov004_021fa638
        .global func_ov004_021f1c84
        .arm
func_ov004_021f1c84:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    mov r4, r0
    bl func_ov004_021f1144
    cmp r0, #0x0
    bne .L_28
    mov r0, #0x9
    bl func_ov004_021f8988
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_28:
    cmp r4, #0x8
    addls pc, pc, r4, lsl #0x2
    b .L_a0
    b .L_a0
    b .L_a0
    b .L_58
    b .L_58
    b .L_a0
    b .L_a0
    b .L_a0
    b .L_7c
    b .L_7c
.L_58:
    mov r0, #0x6
    bl func_ov004_021f8988
    sub r0, r4, #0x2
    eors r0, r0, #0x1
    movne r0, #0x1
    moveq r0, #0x0
    bl func_ov004_021f1c0c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_7c:
    mov r0, #0x6
    bl func_ov004_021f8988
    sub r0, r4, #0x7
    eors r0, r0, #0x1
    movne r0, #0x1
    moveq r0, #0x0
    bl func_ov004_021f1bd4
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_a0:
    ldr r0, _LIT0
    sub r1, r4, #0xb
    ldr r0, [r0]
    cmp r1, #0x1
    strb r4, [r0, #0x40]
    bhi .L_11c
    bl func_ov004_021f0174
    bl func_ov004_021effb8
    cmp r0, #0x0
    bne .L_fc
    mov r0, #0x9
    bl func_ov004_021f8988
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0x6
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa638
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_fc:
    cmp r4, #0xb
    bne .L_110
    mov r0, #0x6
    bl func_ov004_021f8988
    b .L_15c
.L_110:
    mov r0, #0xe
    bl func_ov004_021f8988
    b .L_15c
.L_11c:
    cmp r4, #0xd
    bne .L_134
    bl func_ov004_021f0174
    mov r0, #0x7
    bl func_ov004_021f8988
    b .L_15c
.L_134:
    mov r0, #0x6
    bl func_ov004_021f8988
    ldr r0, _LIT2
    ldrb r0, [r0, r4]
    bl func_ov004_021f0930
    mov r2, r0
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021f1020
    bl func_ov004_021f0c04
.L_15c:
    bl func_ov004_021f7650
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293974
_LIT1: .word func_ov004_021eff6c
_LIT2: .word data_ov004_022093c0
_LIT3: .word func_ov004_021f18f8
