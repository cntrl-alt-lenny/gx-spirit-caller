; func_ov004_021ed20c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229394c
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_0208bcf8
        .extern func_ov004_021e340c
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021ec684
        .extern func_ov004_021ec6bc
        .extern func_ov004_021ed1e4
        .extern func_ov004_021f7650
        .extern func_ov004_021f8988
        .extern func_ov004_021fa638
        .global func_ov004_021ed20c
        .arm
func_ov004_021ed20c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, [r0]
    ldr r0, [r1, #0x38]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldrb r0, [r1, #0x57]
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e349c
    cmp r0, #0x0
    beq .L_4c
    cmp r0, #0x1
    beq .L_58
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_4c:
    mov r0, #0x7
    bl func_ov004_021f8988
    b .L_118
.L_58:
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x4
    bne .L_88
    ldr r0, _LIT0
    mov r2, #0x1
    ldr r1, [r0]
    mov r0, #0x6
    strb r2, [r1, #0x54]
    bl func_ov004_021f8988
    bl func_ov004_021ec6bc
    b .L_118
.L_88:
    ldr r0, _LIT2
    mov r1, #0x1c
    ldrh r0, [r0]
    bl func_0208bcf8
    ldr r1, _LIT1
    ldr r2, _LIT0
    ldrb lr, [r1]
    ldr ip, [r2]
    mov r1, #0x2a
    ldr r3, [ip]
    add lr, lr, r0
    mla r0, lr, r1, r3
    ldrb r0, [r0, #0x28]
    cmp r0, #0x2
    bne .L_100
    mov r0, #0x9
    bl func_ov004_021f8988
    bl func_ov004_021f7650
    bl func_ov004_021e340c
    mov r1, #0x1
    mov r0, #0x0
    str r0, [sp]
    mov r2, r1
    mov r0, #0xe
    mvn r3, #0x0
    bl func_ov004_021fa638
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_100:
    mov r0, #0x1
    strb r0, [ip, #0x54]
    ldr r1, [r2]
    mov r0, #0x6
    strb lr, [r1, #0x52]
    bl func_ov004_021f8988
.L_118:
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293954
_LIT1: .word data_ov004_0229394c
_LIT2: .word data_ov004_02293950
_LIT3: .word func_ov004_021ec684
_LIT4: .word func_ov004_021ed1e4
