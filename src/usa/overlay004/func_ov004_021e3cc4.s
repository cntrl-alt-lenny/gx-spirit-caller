; func_ov004_021e3cc4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220a390
        .extern data_ov004_0220a3e0
        .extern data_ov004_022938b4
        .extern func_0208f7d0
        .extern func_0208fb10
        .extern func_ov004_021e38fc
        .extern func_ov004_021e76a4
        .extern func_ov004_021ff740
        .global func_ov004_021e3cc4
        .arm
func_ov004_021e3cc4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0xc0
    mov r1, #0x4
    bl func_ov004_021ff740
    ldr r2, _LIT0
    ldr r1, _LIT1
    str r0, [r2]
    ldr r0, _LIT2
    bl func_ov004_021e38fc
    bl func_ov004_021e76a4
    cmp r0, #0x0
    beq .L_44
    cmp r0, #0x1
    beq .L_5c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_44:
    ldr r0, _LIT3
    ldr r1, _LIT4
    ldr r0, [r0]
    bl func_ov004_021e38fc
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_5c:
    ldr r0, _LIT3
    ldr r1, _LIT4
    ldr r0, [r0, #0x4]
    bl func_ov004_021e38fc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022938b4
_LIT1: .word func_0208f7d0
_LIT2: .word data_ov004_0220a3e0
_LIT3: .word data_ov004_0220a390
_LIT4: .word func_0208fb10
