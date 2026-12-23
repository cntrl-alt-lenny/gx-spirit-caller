; func_ov004_021e8858 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293900
        .extern data_ov004_02293904
        .extern func_ov004_021e35dc
        .extern func_ov004_021e39a4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021ea130
        .extern func_ov004_021f4e50
        .extern func_ov004_021fdad8
        .extern func_ov004_021feac4
        .extern func_ov004_021ff5d4
        .global func_ov004_021e8858
        .arm
func_ov004_021e8858:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x0
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    bl func_ov004_021e39a4
    bl func_ov004_021e35dc
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_021fdad8
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
    mov r0, #0x0
    mov r1, #0x14
    bl func_ov004_021ff5d4
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_7c
    cmp r0, #0x1
    beq .L_98
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_7c:
    mov r0, #0x1
    mov r1, #0x0
    bl func_ov004_021e7730
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7730
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293904
_LIT1: .word data_ov004_02293900
_LIT2: .word func_ov004_021f4e50
_LIT3: .word func_ov004_021ea130
