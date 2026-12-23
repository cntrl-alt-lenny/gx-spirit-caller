; func_ov004_021e7b98 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938cc
        .extern data_ov004_022938d8
        .global func_ov004_021e7b98
        .arm
func_ov004_021e7b98:
    ldr r3, _LIT0
    ldr r2, _LIT1
    strb r0, [r3]
    str r1, [r2]
    cmp r0, #0x0
    blt .L_20
    cmp r0, #0x5
    ble .L_28
.L_20:
    mov r0, #0x0
    bx lr
.L_28:
    mov r2, r1, lsl #0x1c
    mov r2, r2, lsr #0x1c
    cmp r2, #0x1
    movhi r0, #0x0
    bxhi lr
    cmp r0, #0x0
    beq .L_54
    mov r1, r1, lsr #0x4
    ands r1, r1, #0x1
    movne r0, #0x0
    bxne lr
.L_54:
    cmp r0, #0x0
    bne .L_74
    ldr r0, _LIT1
    ldr r0, [r0]
    mov r0, r0, lsr #0x4
    ands r0, r0, #0x1
    moveq r0, #0x0
    bxeq lr
.L_74:
    mov r0, #0x1
    bx lr
_LIT0: .word data_ov004_022938cc
_LIT1: .word data_ov004_022938d8
