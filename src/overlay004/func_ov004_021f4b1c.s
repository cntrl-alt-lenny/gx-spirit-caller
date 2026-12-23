; func_ov004_021f4b1c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022096fc
        .extern data_ov004_02293bf0
        .extern data_ov004_02293bf4
        .extern func_ov004_021e3620
        .extern func_ov004_021e367c
        .extern func_ov004_021e36b0
        .extern func_ov004_021e78b8
        .extern func_ov004_021e78d0
        .extern func_ov004_021e7958
        .extern func_ov004_021e8698
        .extern func_ov004_021f42b4
        .extern func_ov004_021f43c8
        .extern func_ov004_021f4540
        .extern func_ov004_021f4ad8
        .extern func_ov004_021f85c0
        .extern func_ov004_021f86a8
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa898
        .global func_ov004_021f4b1c
        .arm
func_ov004_021f4b1c:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    bl func_ov004_021e36b0
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_6c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_24:
    bl func_ov004_021e78b8
    cmp r0, #0x0
    beq .L_3c
    cmp r0, #0x1
    beq .L_58
    b .L_114
.L_3c:
    mov r0, #0x7
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    mov r1, #0x2
    ldr r0, [r0]
    strb r1, [r0, #0x1d]
    b .L_114
.L_58:
    bl func_ov004_021e3620
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_6c:
    ldr r0, _LIT0
    mov r2, #0x1
    ldr r1, [r0]
    ldr r0, _LIT2
    strb r2, [r1, #0x1d]
    ldrb r0, [r0]
    cmp r0, #0x4
    bcc .L_fc
    sub r4, r0, #0x4
    mov r0, r4
    bl func_ov004_021f86a8
    cmp r0, #0xff
    bne .L_b8
    mov r0, #0x9
    bl func_ov004_021f8be8
    mvn r0, #0x0
    bl func_ov004_021e367c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_b8:
    mov r0, #0x6
    bl func_ov004_021f8be8
    bl func_ov004_021e78d0
    add r2, r4, #0x1
    str r2, [sp]
    ldr r1, _LIT3
    mov r2, #0x1
    ldrsb r3, [r1, r0]
    mov r0, #0x46
    mov r1, #0x0
    bl func_ov004_021fa898
    bl func_ov004_021f4540
    bl func_ov004_021e3620
    ldr r0, _LIT4
    bl func_ov004_021e7958
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_fc:
    cmp r0, #0x2
    bhi .L_108
    bl func_ov004_021f85c0
.L_108:
    mov r0, #0x6
    bl func_ov004_021f8be8
    bl func_ov004_021f42b4
.L_114:
    ldr r0, _LIT5
    bl func_ov004_021e7958
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bf4
_LIT1: .word func_ov004_021e8698
_LIT2: .word data_ov004_02293bf0
_LIT3: .word data_ov004_022096fc
_LIT4: .word func_ov004_021f43c8
_LIT5: .word func_ov004_021f4ad8
