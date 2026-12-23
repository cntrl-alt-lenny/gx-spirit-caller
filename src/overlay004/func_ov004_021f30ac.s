; func_ov004_021f30ac - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bdc
        .extern func_ov004_021e3620
        .extern func_ov004_021e7958
        .extern func_ov004_021e8494
        .extern func_ov004_021e84c0
        .extern func_ov004_021f3074
        .extern func_ov004_021f32dc
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa898
        .global func_ov004_021f30ac
        .arm
func_ov004_021f30ac:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e84c0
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
    bl func_ov004_021f8b84
    bl func_ov004_021e8494
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_50:
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f8b84
    mov r0, #0x9
    bl func_ov004_021f8be8
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0xd
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa898
    bl func_ov004_021e3620
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bl func_ov004_021f8b84
    mov r0, #0x12
    bl func_ov004_021f8be8
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0xe
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa898
    bl func_ov004_021e3620
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bdc
_LIT1: .word func_ov004_021f32dc
_LIT2: .word func_ov004_021f3074
