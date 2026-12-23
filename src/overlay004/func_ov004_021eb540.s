; func_ov004_021eb540 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b88
        .extern func_ov004_021e7958
        .extern func_ov004_021eb4f4
        .extern func_ov004_021fec44
        .extern func_ov004_021ff890
        .global func_ov004_021eb540
        .arm
func_ov004_021eb540:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x2
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fec44
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff890
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_58
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x2
    mov r3, #0x8
    bl func_ov004_021fec44
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff890
.L_58:
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b88
_LIT1: .word func_ov004_021eb4f4
