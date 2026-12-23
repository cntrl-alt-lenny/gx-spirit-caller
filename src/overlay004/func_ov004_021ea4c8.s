; func_ov004_021ea4c8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b7c
        .extern func_ov004_021e2ff0
        .extern func_ov004_021e4030
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021e82f8
        .extern func_ov004_021ea980
        .extern func_ov004_021eb250
        .extern func_ov004_021eb64c
        .extern func_ov004_021fed24
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .global func_ov004_021ea4c8
        .arm
func_ov004_021ea4c8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e82f8
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e4030
    bl func_ov004_021e2ff0
    mov r0, #0x0
    bl func_ov004_021feff8
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_74
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_74:
    cmp r0, #0x2
    bne .L_8c
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_8c:
    ldr r0, _LIT3
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b7c
_LIT1: .word func_ov004_021eb64c
_LIT2: .word func_ov004_021eb250
_LIT3: .word func_ov004_021ea980
