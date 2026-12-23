; func_ov004_021f5b94 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7958
        .extern func_ov004_021f5b50
        .extern func_ov004_021fec44
        .extern func_ov004_021ff890
        .global func_ov004_021f5b94
        .arm
func_ov004_021f5b94:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    mov r0, #0x2
    mov r1, #0x0
    mov r2, #0x15
    mov r3, #0x8
    bl func_ov004_021fec44
    mov r0, #0x0
    mov r1, #0x15
    bl func_ov004_021ff890
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e78e0
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_60
    mov r1, #0x1
    mov r2, r1
    mov r0, #0x2
    mov r3, #0x8
    bl func_ov004_021fec44
    mov r0, #0x1
    mov r1, r0
    bl func_ov004_021ff890
.L_60:
    ldr r0, _LIT0
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word func_ov004_021f5b50
