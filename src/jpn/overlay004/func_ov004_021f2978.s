; func_ov004_021f2978 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293978
        .extern func_ov004_021e340c
        .extern func_ov004_021e7744
        .extern func_ov004_021e82ac
        .extern func_ov004_021f2940
        .extern func_ov004_021f2b6c
        .extern func_ov004_021f8924
        .extern func_ov004_021f8988
        .extern func_ov004_021fa638
        .global func_ov004_021f2978
        .arm
func_ov004_021f2978:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e82ac
    cmp r0, #0x2
    beq .L_24
    cmp r0, #0x4
    beq .L_40
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    ldr r1, _LIT0
    mov r2, #0x1
    ldr r0, _LIT1
    strb r2, [r1]
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_40:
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
_LIT0: .word data_ov004_02293978
_LIT1: .word func_ov004_021f2b6c
_LIT2: .word func_ov004_021f2940
