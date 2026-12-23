; func_ov004_021f6b54 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c18
        .extern func_ov004_021e3620
        .extern func_ov004_021e7958
        .extern func_ov004_021f6a88
        .extern func_ov004_021f6b1c
        .extern func_ov004_021f6de0
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .extern func_ov004_021f9d40
        .extern func_ov004_021fa898
        .global func_ov004_021f6b54
        .arm
func_ov004_021f6b54:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    ldrb r2, [r1]
    cmp r2, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_ec
    b .L_38
    b .L_7c
    b .L_98
    b .L_d0
.L_38:
    mov r0, #0x3
    strb r0, [r1]
    bl func_ov004_021f8b84
    mov r0, #0x12
    bl func_ov004_021f8be8
    mov r1, #0x1
    mov ip, #0x0
    mov r2, r1
    mov r0, #0x10
    mvn r3, #0x0
    str ip, [sp]
    bl func_ov004_021fa898
    bl func_ov004_021e3620
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_7c:
    mov r0, #0x1
    strb r0, [r1]
    bl func_ov004_021f8b84
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    bl func_ov004_021f8b84
    mov r0, #0x0
    bl func_ov004_021f9d40
    mov r1, #0x0
    mov r0, #0x11
    mov r2, #0x1
    mvn r3, #0x0
    str r1, [sp]
    bl func_ov004_021fa898
    bl func_ov004_021e3620
    ldr r0, _LIT3
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_d0:
    mov r0, #0x2
    strb r0, [r1]
    bl func_ov004_021f8b84
    mov r0, #0x9
    bl func_ov004_021f8be8
    ldr r0, _LIT2
    bl func_ov004_021e7958
.L_ec:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c18
_LIT1: .word func_ov004_021f6b1c
_LIT2: .word func_ov004_021f6de0
_LIT3: .word func_ov004_021f6a88
