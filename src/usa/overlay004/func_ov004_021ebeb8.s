; func_ov004_021ebeb8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229393c
        .extern func_ov004_021e2ddc
        .extern func_ov004_021e343c
        .extern func_ov004_021e35dc
        .extern func_ov004_021e7504
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021ec60c
        .extern func_ov004_021f5600
        .extern func_ov004_021feac4
        .extern func_ov004_021fed98
        .extern func_ov004_021ff5d4
        .global func_ov004_021ebeb8
        .arm
func_ov004_021ebeb8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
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
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    bl func_ov004_021e7504
    bl func_ov004_021e2ddc
    mov r0, #0x0
    bl func_ov004_021fed98
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_94
    bl func_ov004_021e35dc
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
.L_94:
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff5d4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_cc
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_cc:
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7730
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229393c
_LIT1: .word func_ov004_021f5600
_LIT2: .word func_ov004_021ec60c
