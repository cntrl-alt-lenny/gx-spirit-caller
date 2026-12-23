; func_ov004_021ea2b4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229391c
        .extern func_ov004_021e2ddc
        .extern func_ov004_021e3e1c
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021e80e4
        .extern func_ov004_021ea76c
        .extern func_ov004_021eb03c
        .extern func_ov004_021eb438
        .extern func_ov004_021feac4
        .extern func_ov004_021fed98
        .extern func_ov004_021ff5d4
        .global func_ov004_021ea2b4
        .arm
func_ov004_021ea2b4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e80e4
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    bl func_ov004_021e3e1c
    bl func_ov004_021e2ddc
    mov r0, #0x0
    bl func_ov004_021fed98
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff5d4
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_74
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_74:
    cmp r0, #0x2
    bne .L_8c
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_8c:
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229391c
_LIT1: .word func_ov004_021eb438
_LIT2: .word func_ov004_021eb03c
_LIT3: .word func_ov004_021ea76c
