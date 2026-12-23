; func_ov004_021eb288 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b8c
        .extern func_ov004_021e3650
        .extern func_ov004_021e37f0
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021ea344
        .extern func_ov004_021ebf40
        .extern func_ov004_021fed24
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .global func_ov004_021eb288
        .arm
func_ov004_021eb288:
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
    bl func_ov004_021e3650
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feff8
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_68
    bl func_ov004_021e37f0
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
.L_68:
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_a0
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_a0:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b8c
_LIT1: .word func_ov004_021ea344
_LIT2: .word func_ov004_021ebf40
