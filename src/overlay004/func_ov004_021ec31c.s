; func_ov004_021ec31c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b9c
        .extern data_ov004_02293ba4
        .extern func_ov004_021e3620
        .extern func_ov004_021e76a8
        .extern func_ov004_021e7958
        .extern func_ov004_021ebfec
        .extern func_ov004_021ec070
        .extern func_ov004_021ec274
        .extern func_ov004_021ec2d0
        .extern func_ov004_021ec2d4
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa898
        .extern func_ov004_02200aa0
        .global func_ov004_021ec31c
        .arm
func_ov004_021ec31c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021ec2d4
    bl func_ov004_021ec2d0
    bl func_ov004_021ec274
    bl func_ov004_021e76a8
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    cmp r0, #0x1
    beq .L_3c
    cmp r0, #0x2
    beq .L_7c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_3c:
    ldr r0, _LIT0
    ldr r1, [r0]
    cmp r1, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r2, _LIT1
    mov r0, #0x1
    strb r0, [r2]
    bl func_ov004_02200aa0
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT2
    str r2, [r1]
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_7c:
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021f8b84
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0xc
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa898
    mov r0, #0x9
    bl func_ov004_021f8be8
    bl func_ov004_021e3620
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    bl func_ov004_02200aa0
    ldr r1, _LIT0
    mov r2, #0x0
    ldr r0, _LIT3
    str r2, [r1]
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293ba4
_LIT1: .word data_ov004_02293b9c
_LIT2: .word func_ov004_021ebfec
_LIT3: .word func_ov004_021ec070
