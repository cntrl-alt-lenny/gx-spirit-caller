; func_ov004_021f373c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293984
        .extern func_ov004_021e34b0
        .extern func_ov004_021e7744
        .extern func_ov004_021f365c
        .extern func_ov004_021fe9e4
        .extern func_ov004_021feac4
        .global func_ov004_021f373c
        .arm
func_ov004_021f373c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x1
    bl func_ov004_021feac4
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_30
    bl func_ov004_021e34b0
.L_30:
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_54
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fe9e4
.L_54:
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x14
    mov r3, #0x8
    bl func_ov004_021fe9e4
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293984
_LIT1: .word func_ov004_021f365c
