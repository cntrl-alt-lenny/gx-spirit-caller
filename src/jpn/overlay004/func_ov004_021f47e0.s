; func_ov004_021f47e0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293990
        .extern data_ov004_02293994
        .extern func_ov004_021e34b0
        .extern func_ov004_021e7744
        .extern func_ov004_021f4620
        .extern func_ov004_021f88a0
        .extern func_ov004_021fe9e4
        .extern func_ov004_021feac4
        .global func_ov004_021f47e0
        .arm
func_ov004_021f47e0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1d]
    cmp r0, #0x1
    bne .L_54
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x3
    beq .L_50
    bl func_ov004_021f88a0
    ldrb r0, [r0, #0xe7]
    cmp r0, #0xff
    beq .L_54
.L_50:
    bl func_ov004_021e34b0
.L_54:
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fe9e4
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x14
    mov r3, #0x8
    bl func_ov004_021fe9e4
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293994
_LIT1: .word data_ov004_02293990
_LIT2: .word func_ov004_021f4620
