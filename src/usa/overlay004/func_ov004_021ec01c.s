; func_ov004_021ec01c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293944
        .extern func_ov004_021e340c
        .extern func_ov004_021e7744
        .extern func_ov004_021ebfac
        .extern func_ov004_021fe848
        .extern func_ov004_02200840
        .global func_ov004_021ec01c
        .arm
func_ov004_021ec01c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e340c
    ldr r0, _LIT0
    ldr r1, [r0]
    cmp r1, #0x0
    beq .L_24
    mov r0, #0x1
    bl func_ov004_02200840
.L_24:
    mov r0, #0x8
    bl func_ov004_021fe848
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293944
_LIT1: .word func_ov004_021ebfac
