; func_ov004_021ebb10 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b98
        .extern func_ov004_021e7958
        .extern func_ov004_021e82e0
        .extern func_ov004_021ebd20
        .extern func_ov004_021f8b84
        .extern func_ov004_021f8be8
        .global func_ov004_021ebb10
        .arm
func_ov004_021ebb10:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021f8b84
    cmp r4, #0x0
    bne .L_2c
    ldr r1, _LIT0
    mov r2, #0x1
    mov r0, #0x10
    strb r2, [r1]
    bl func_ov004_021f8be8
    b .L_40
.L_2c:
    ldr r1, _LIT0
    mov r2, #0x2
    mov r0, #0x12
    strb r2, [r1]
    bl func_ov004_021f8be8
.L_40:
    mov r0, #0x0
    bl func_ov004_021e82e0
    ldr r0, _LIT1
    bl func_ov004_021e7958
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b98
_LIT1: .word func_ov004_021ebd20
