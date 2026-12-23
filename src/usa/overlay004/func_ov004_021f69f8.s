; func_ov004_021f69f8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939b8
        .extern func_ov004_021e2ddc
        .extern func_ov004_021e343c
        .extern func_ov004_021e35dc
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021f4e50
        .extern func_ov004_021f6340
        .extern func_ov004_021f6758
        .extern func_ov004_021f9af8
        .extern func_ov004_021feac4
        .extern func_ov004_021fed98
        .extern func_ov004_021ff5d4
        .global func_ov004_021f69f8
        .arm
func_ov004_021f69f8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x2
    bne .L_40
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
.L_40:
    bl func_ov004_021e343c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021f9af8
    bl func_ov004_021e2ddc
    mov r0, #0x0
    bl func_ov004_021fed98
    ldr r0, _LIT0
    ldrb r0, [r0]
    add r0, r0, #0xfe
    and r0, r0, #0xff
    cmp r0, #0x1
    bhi .L_88
    bl func_ov004_021e35dc
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
.L_88:
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff5d4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x2
    bne .L_c0
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_c0:
    cmp r0, #0x3
    bne .L_e4
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_e4:
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7730
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939b8
_LIT1: .word func_ov004_021f4e50
_LIT2: .word func_ov004_021f6758
_LIT3: .word func_ov004_021f6340
