; func_ov004_021f4878 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293994
        .extern func_ov004_021e340c
        .extern func_ov004_021e7744
        .extern func_ov004_021f47e0
        .extern func_ov004_021f9044
        .extern func_ov004_021fe848
        .global func_ov004_021f4878
        .arm
func_ov004_021f4878:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1d]
    cmp r0, #0x2
    bne .L_20
    bl func_ov004_021f9044
.L_20:
    bl func_ov004_021e340c
    mov r0, #0x8
    bl func_ov004_021fe848
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293994
_LIT1: .word func_ov004_021f47e0
