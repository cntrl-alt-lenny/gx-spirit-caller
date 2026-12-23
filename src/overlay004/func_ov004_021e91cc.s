; func_ov004_021e91cc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e3620
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021e9000
        .extern func_ov004_021e91a4
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa898
        .global func_ov004_021e91cc
        .arm
func_ov004_021e91cc:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e36b0
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_3c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x7
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_3c:
    mov r0, #0x6
    bl func_ov004_021f8be8
    mov r1, #0x0
    mov r0, #0x18
    mov r2, #0x1
    mvn r3, #0x0
    str r1, [sp]
    bl func_ov004_021fa898
    bl func_ov004_021e3620
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e91a4
_LIT1: .word func_ov004_021e9000
