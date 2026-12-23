; func_ov004_021f5010 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0229399c
        .extern data_ov004_022939a0
        .extern data_ov004_022939a4
        .extern func_ov004_021e343c
        .extern func_ov004_021e35dc
        .extern func_ov004_021e39a4
        .extern func_ov004_021e76f4
        .extern func_ov004_021e7730
        .extern func_ov004_021e7744
        .extern func_ov004_021ec374
        .extern func_ov004_021eff30
        .extern func_ov004_021f2488
        .extern func_ov004_021f3a34
        .extern func_ov004_021f3fdc
        .extern func_ov004_021f4e50
        .extern func_ov004_021fdad8
        .extern func_ov004_021feac4
        .extern func_ov004_021ff5d4
        .global func_ov004_021f5010
        .arm
func_ov004_021f5010:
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
    bne .L_98
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7730
    ldr r0, _LIT2
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_98:
    ldr r0, _LIT3
    ldrsb r0, [r0]
    cmp r0, #0x3
    addls pc, pc, r0, lsl #0x2
    b .L_138
    b .L_bc
    b .L_d8
    b .L_f4
    b .L_110
.L_bc:
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_d8:
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT5
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_f4:
    mov r0, #0x2
    mov r1, #0x1
    bl func_ov004_021e7730
    ldr r0, _LIT6
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_110:
    mov r0, #0x2
    mov r1, #0x0
    bl func_ov004_021e7730
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021e76f4
    mov r0, #0x1
    bl func_ov004_021eff30
    ldr r0, _LIT7
    bl func_ov004_021e7744
.L_138:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939a4
_LIT1: .word data_ov004_022939a0
_LIT2: .word func_ov004_021f4e50
_LIT3: .word data_ov004_0229399c
_LIT4: .word func_ov004_021f3fdc
_LIT5: .word func_ov004_021ec374
_LIT6: .word func_ov004_021f3a34
_LIT7: .word func_ov004_021f2488
