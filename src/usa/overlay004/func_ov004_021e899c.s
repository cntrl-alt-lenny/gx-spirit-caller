; func_ov004_021e899c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021e8484
        .extern func_ov004_021e8784
        .extern func_ov004_021e8974
        .extern func_ov004_021f8988
        .global func_ov004_021e899c
        .arm
func_ov004_021e899c:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021e349c
    cmp r0, #0x0
    beq .L_24
    cmp r0, #0x1
    beq .L_3c
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_24:
    mov r0, #0x7
    bl func_ov004_021f8988
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_3c:
    mov r0, #0x6
    bl func_ov004_021f8988
    bl func_ov004_021e8784
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e8484
_LIT1: .word func_ov004_021e8974
