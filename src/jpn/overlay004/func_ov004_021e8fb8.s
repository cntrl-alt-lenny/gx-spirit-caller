; func_ov004_021e8fb8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021e340c
        .extern func_ov004_021e349c
        .extern func_ov004_021e7744
        .extern func_ov004_021e8dec
        .extern func_ov004_021e8f90
        .extern func_ov004_021f8988
        .extern func_ov004_021fa638
        .global func_ov004_021e8fb8
        .arm
func_ov004_021e8fb8:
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
    mov r1, #0x0
    mov r0, #0x18
    mov r2, #0x1
    mvn r3, #0x0
    str r1, [sp]
    bl func_ov004_021fa638
    bl func_ov004_021e340c
    ldr r0, _LIT1
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021e8f90
_LIT1: .word func_ov004_021e8dec
