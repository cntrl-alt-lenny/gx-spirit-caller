; func_ov004_021e9b04 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0229390c
        .extern data_ov004_02293910
        .extern data_ov004_02293914
        .extern data_ov004_02293918
        .extern func_ov004_021e343c
        .extern func_ov004_021e35dc
        .extern func_ov004_021e39a4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021e8d3c
        .extern func_ov004_021e920c
        .extern func_ov004_021e99f4
        .extern func_ov004_021eadd8
        .extern func_ov004_021fdad8
        .extern func_ov004_021feac4
        .extern func_ov004_021ff5d4
        .extern func_ov004_022000b0
        .global func_ov004_021e9b04
        .arm
func_ov004_021e9b04:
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
    bl func_ov004_021e343c
    cmp r0, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_ov004_022000b0
    bl func_ov004_021e39a4
    bl func_ov004_021e35dc
    ldr r0, _LIT1
    ldr r0, [r0]
    bl func_ov004_021fdad8
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff5d4
    mov r0, #0x0
    mov r1, #0x14
    bl func_ov004_021ff5d4
    ldr r0, _LIT2
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_a4
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e7730
    ldr r0, _LIT3
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_a4:
    ldr r0, _LIT4
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_cc
    cmp r0, #0x1
    beq .L_e8
    cmp r0, #0x2
    beq .L_104
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_cc:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT5
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_e8:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT6
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_104:
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT7
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293918
_LIT1: .word data_ov004_02293914
_LIT2: .word data_ov004_02293910
_LIT3: .word func_ov004_021e8d3c
_LIT4: .word data_ov004_0229390c
_LIT5: .word func_ov004_021e99f4
_LIT6: .word func_ov004_021e920c
_LIT7: .word func_ov004_021eadd8
