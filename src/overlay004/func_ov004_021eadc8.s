; func_ov004_021eadc8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b80
        .extern func_ov004_021e36b0
        .extern func_ov004_021e7958
        .extern func_ov004_021eada0
        .extern func_ov004_021f8be8
        .global func_ov004_021eadc8
        .arm
func_ov004_021eadc8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e36b0
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_30
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x7
    bl func_ov004_021f8be8
    b .L_44
.L_30:
    mov r0, #0x6
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
.L_44:
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b80
_LIT1: .word func_ov004_021eada0
