; func_ov004_021f5cd4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e76cc
        .extern func_ov004_021e7744
        .extern func_ov004_021f5c18
        .extern func_ov004_021f9044
        .extern func_ov004_021fe9e4
        .global func_ov004_021f5cd4
        .arm
func_ov004_021f5cd4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e76cc
    ldr r0, [sp]
    cmp r0, #0x0
    beq .L_24
    bl func_ov004_021f9044
.L_24:
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x3
    mov r3, #0x8
    bl func_ov004_021fe9e4
    mov r0, #0x3
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fe9e4
    ldr r0, _LIT0
    bl func_ov004_021e7744
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f5c18
