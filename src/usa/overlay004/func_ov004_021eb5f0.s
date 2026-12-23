; func_ov004_021eb5f0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293934
        .extern func_ov004_021e7744
        .extern func_ov004_021eb578
        .extern func_ov004_021fa5bc
        .extern func_ov004_021fe9e4
        .global func_ov004_021eb5f0
        .arm
func_ov004_021eb5f0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa5bc
    cmp r0, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_3c
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fe9e4
.L_3c:
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fe9e4
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293934
_LIT1: .word func_ov004_021eb578
