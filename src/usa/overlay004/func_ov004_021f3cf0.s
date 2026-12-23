; func_ov004_021f3cf0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293988
        .extern data_ov004_0229398c
        .extern func_ov004_021e340c
        .extern func_ov004_021e7744
        .extern func_ov004_021f3ae4
        .extern func_ov004_021f3c5c
        .extern func_ov004_021f7a78
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .extern func_ov004_021fa638
        .global func_ov004_021f3cf0
        .arm
func_ov004_021f3cf0:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldr r0, _LIT0
    ldrh r1, [r0]
    add r1, r1, #0x1
    strh r1, [r0]
    ldrh r0, [r0]
    cmp r0, #0x12c
    addcc sp, sp, #0xc
    ldmccia sp!, {pc}
    bl func_ov004_021f8924
    add r0, sp, #0x4
    bl func_ov004_021f7a78
    cmp r0, #0x0
    bne .L_80
    ldr r0, _LIT1
    mov r3, #0x2
    strb r3, [r0]
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0xf
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa638
    mov r0, #0x12
    bl func_ov004_021f8988
    bl func_ov004_021e340c
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0xc
    ldmia sp!, {pc}
.L_80:
    cmp r0, #0x0
    mov r3, #0x0
    ble .L_ac
    ldr r2, [sp, #0x4]
.L_90:
    ldrb r1, [r2, #0x28]
    cmp r1, #0x2
    bne .L_ac
    add r3, r3, #0x1
    cmp r3, r0
    add r2, r2, #0x2a
    blt .L_90
.L_ac:
    cmp r3, r0
    bne .L_f8
    ldr r0, _LIT1
    mov r3, #0x3
    strb r3, [r0]
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0xe
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa638
    mov r0, #0x12
    bl func_ov004_021f8988
    bl func_ov004_021e340c
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0xc
    ldmia sp!, {pc}
.L_f8:
    ldr r1, _LIT1
    mov r2, #0x1
    mov r0, #0xf
    strb r2, [r1]
    bl func_ov004_021f8988
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229398c
_LIT1: .word data_ov004_02293988
_LIT2: .word func_ov004_021f3ae4
_LIT3: .word func_ov004_021f3c5c
