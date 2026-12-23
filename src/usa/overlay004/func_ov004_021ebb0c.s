; func_ov004_021ebb0c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293938
        .extern func_ov004_021e340c
        .extern func_ov004_021e7744
        .extern func_ov004_021e813c
        .extern func_ov004_021eba7c
        .extern func_ov004_021fe848
        .global func_ov004_021ebb0c
        .arm
func_ov004_021ebb0c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    bne .L_1c
    bl func_ov004_021e813c
.L_1c:
    bl func_ov004_021e340c
    mov r0, #0x8
    bl func_ov004_021fe848
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293938
_LIT1: .word func_ov004_021eba7c
