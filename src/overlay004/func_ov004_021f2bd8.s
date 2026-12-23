; func_ov004_021f2bd8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bd8
        .extern func_ov004_021e3620
        .extern func_ov004_021e7958
        .extern func_ov004_021e84c0
        .extern func_ov004_021f2ba0
        .extern func_ov004_021f2dcc
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa898
        .global func_ov004_021f2bd8
        .arm
func_ov004_021f2bd8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e84c0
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
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_40:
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
_LIT0: .word data_ov004_02293bd8
_LIT1: .word func_ov004_021f2dcc
_LIT2: .word func_ov004_021f2ba0
