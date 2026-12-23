; func_ov004_021f48bc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220949c
        .extern data_ov004_02293990
        .extern data_ov004_02293994
        .extern func_ov004_021e340c
        .extern func_ov004_021e3468
        .extern func_ov004_021e349c
        .extern func_ov004_021e76a4
        .extern func_ov004_021e76bc
        .extern func_ov004_021e7744
        .extern func_ov004_021e8484
        .extern func_ov004_021f4054
        .extern func_ov004_021f4168
        .extern func_ov004_021f42e0
        .extern func_ov004_021f4878
        .extern func_ov004_021f8360
        .extern func_ov004_021f8448
        .extern func_ov004_021f8988
        .extern func_ov004_021fa638
        .global func_ov004_021f48bc
        .arm
func_ov004_021f48bc:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    bl func_ov004_021e349c
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_6c
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_24:
    bl func_ov004_021e76a4
    cmp r0, #0x0
    beq .L_3c
    cmp r0, #0x1
    beq .L_58
    b .L_114
.L_3c:
    mov r0, #0x7
    bl func_ov004_021f8988
    ldr r0, _LIT0
    mov r1, #0x2
    ldr r0, [r0]
    strb r1, [r0, #0x1d]
    b .L_114
.L_58:
    bl func_ov004_021e340c
    ldr r0, _LIT1
    bl func_ov004_021e7744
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
    bl func_ov004_021f8448
    cmp r0, #0xff
    bne .L_b8
    mov r0, #0x9
    bl func_ov004_021f8988
    mvn r0, #0x0
    bl func_ov004_021e3468
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_b8:
    mov r0, #0x6
    bl func_ov004_021f8988
    bl func_ov004_021e76bc
    add r2, r4, #0x1
    str r2, [sp]
    ldr r1, _LIT3
    mov r2, #0x1
    ldrsb r3, [r1, r0]
    mov r0, #0x46
    mov r1, #0x0
    bl func_ov004_021fa638
    bl func_ov004_021f42e0
    bl func_ov004_021e340c
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_fc:
    cmp r0, #0x2
    bhi .L_108
    bl func_ov004_021f8360
.L_108:
    mov r0, #0x6
    bl func_ov004_021f8988
    bl func_ov004_021f4054
.L_114:
    ldr r0, _LIT5
    bl func_ov004_021e7744
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293994
_LIT1: .word func_ov004_021e8484
_LIT2: .word data_ov004_02293990
_LIT3: .word data_ov004_0220949c
_LIT4: .word func_ov004_021f4168
_LIT5: .word func_ov004_021f4878
