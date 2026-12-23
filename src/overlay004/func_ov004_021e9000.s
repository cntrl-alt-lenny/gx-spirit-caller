; func_ov004_021e9000 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b68
        .extern func_ov004_021e7958
        .extern func_ov004_021e8fd4
        .extern func_ov004_021f8be8
        .extern func_ov004_021fa838
        .extern func_ov004_021fa84c
        .global func_ov004_021e9000
        .arm
func_ov004_021e9000:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fa838
    cmp r0, #0x0
    beq .L_38
    cmp r0, #0x1
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0xe
    bl func_ov004_021f8be8
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
    b .L_40
.L_38:
    mov r0, #0x7
    bl func_ov004_021f8be8
.L_40:
    bl func_ov004_021fa84c
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b68
_LIT1: .word func_ov004_021e8fd4
