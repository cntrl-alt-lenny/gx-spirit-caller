; func_ov004_021e7718 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b24
        .extern data_ov004_02293b28
        .extern func_ov004_021de638
        .extern func_ov004_021f82a8
        .extern func_ov004_021ff92c
        .global func_ov004_021e7718
        .arm
func_ov004_021e7718:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021de638
    cmp r4, #0x0
    beq .L_44
    ldr r0, _LIT0
    ldr r1, [r0]
    ldrb r0, [r1, #0x116]
    cmp r0, #0x0
    bne .L_44
    ldr r0, _LIT1
    ldrb r0, [r0]
    cmp r0, #0x1
    bne .L_44
    ldr r0, _LIT2
    add r0, r1, r0
    bl func_ov004_021f82a8
.L_44:
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b28
_LIT1: .word data_ov004_02293b24
_LIT2: .word 0x00000117
