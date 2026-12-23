; func_ov004_021f2e4c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229397c
        .extern func_ov004_021e340c
        .extern func_ov004_021e7744
        .extern func_ov004_021e8280
        .extern func_ov004_021e82ac
        .extern func_ov004_021f2e14
        .extern func_ov004_021f307c
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .extern func_ov004_021fa638
        .global func_ov004_021f2e4c
        .arm
func_ov004_021f2e4c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e82ac
    cmp r0, #0x3
    beq .L_2c
    cmp r0, #0x4
    beq .L_50
    cmp r0, #0x5
    beq .L_98
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_2c:
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
    bl func_ov004_021f8924
    bl func_ov004_021e8280
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_50:
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f8924
    mov r0, #0x9
    bl func_ov004_021f8988
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0xd
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa638
    bl func_ov004_021e340c
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f8924
    mov r0, #0x12
    bl func_ov004_021f8988
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0xe
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa638
    bl func_ov004_021e340c
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229397c
_LIT1: .word func_ov004_021f307c
_LIT2: .word func_ov004_021f2e14
