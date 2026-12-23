; func_ov004_021f6c58 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c18
        .extern func_ov004_021e2ff0
        .extern func_ov004_021e3650
        .extern func_ov004_021e37f0
        .extern func_ov004_021e7944
        .extern func_ov004_021e7958
        .extern func_ov004_021f50b0
        .extern func_ov004_021f65a0
        .extern func_ov004_021f69b8
        .extern func_ov004_021f9d58
        .extern func_ov004_021fed24
        .extern func_ov004_021feff8
        .extern func_ov004_021ff834
        .global func_ov004_021f6c58
        .arm
func_ov004_021f6c58:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x2
    bne .L_40
    mov r0, #0x1
    bl func_ov004_021fed24
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
.L_40:
    bl func_ov004_021e3650
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021f9d58
    bl func_ov004_021e2ff0
    mov r0, #0x0
    bl func_ov004_021feff8
    ldr r0, _LIT0
    ldrb r0, [r0]
    add r0, r0, #0xfe
    and r0, r0, #0xff
    cmp r0, #0x1
    bhi .L_88
    bl func_ov004_021e37f0
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff834
.L_88:
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff834
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x2
    bne .L_c0
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_c0:
    cmp r0, #0x3
    bne .L_e4
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7944
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_e4:
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7944
    ldr r0, _LIT3
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c18
_LIT1: .word func_ov004_021f50b0
_LIT2: .word func_ov004_021f69b8
_LIT3: .word func_ov004_021f65a0
