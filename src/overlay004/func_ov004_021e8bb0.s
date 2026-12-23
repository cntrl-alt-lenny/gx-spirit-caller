; func_ov004_021e8bb0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021e8698
        .extern func_ov004_021e8998
        .extern func_ov004_021e8b88
        .extern func_ov004_021f8be8
        .global func_ov004_021e8bb0
        .arm
func_ov004_021e8bb0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e36b0
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_3c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x7
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_3c:
    mov r0, #0x6
    bl func_ov004_021f8be8
    bl func_ov004_021e8998
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e8698
_LIT1: .word func_ov004_021e8b88
