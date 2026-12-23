; func_ov004_021eb78c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b90
        .extern data_ov004_02293b94
        .extern func_ov004_021e7958
        .extern func_ov004_021e82d4
        .extern func_ov004_021e8350
        .extern func_ov004_021eb6a4
        .extern func_ov004_021fed24
        .global func_ov004_021eb78c
        .arm
func_ov004_021eb78c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_58
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x1
    bne .L_58
    bl func_ov004_021e82d4
    b .L_5c
.L_58:
    bl func_ov004_021e8350
.L_5c:
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b90
_LIT1: .word data_ov004_02293b94
_LIT2: .word func_ov004_021eb6a4
