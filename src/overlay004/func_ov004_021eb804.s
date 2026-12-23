; func_ov004_021eb804 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b94
        .extern func_ov004_021e7958
        .extern func_ov004_021eb78c
        .extern func_ov004_021fa81c
        .extern func_ov004_021fec44
        .global func_ov004_021eb804
        .arm
func_ov004_021eb804:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa81c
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
    bl func_ov004_021fec44
.L_3c:
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fec44
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b94
_LIT1: .word func_ov004_021eb78c
