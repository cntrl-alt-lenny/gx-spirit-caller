; func_ov004_021eb32c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293928
        .extern func_ov004_021e7744
        .extern func_ov004_021eb2e0
        .extern func_ov004_021fe9e4
        .extern func_ov004_021ff630
        .global func_ov004_021eb32c
        .arm
func_ov004_021eb32c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x2
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fe9e4
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff630
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_58
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x2
    mov r3, #0x8
    bl func_ov004_021fe9e4
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff630
.L_58:
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293928
_LIT1: .word func_ov004_021eb2e0
