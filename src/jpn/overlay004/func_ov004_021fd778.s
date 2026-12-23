; func_ov004_021fd778 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a0c
        .extern func_ov004_021fbbcc
        .extern func_ov004_021fd7d8
        .global func_ov004_021fd778
        .arm
func_ov004_021fd778:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0xa90]
    cmp r0, #0x1
    beq .L_2c
    cmp r0, #0x1a
    beq .L_2c
    cmp r0, #0x1d
    bne .L_50
.L_2c:
    bl func_ov004_021fd7d8
    bl func_ov004_021fbbcc
    ldr r0, _LIT0
    mov r2, #0x2
    ldr r1, [r0]
    add sp, sp, #0x4
    strb r2, [r1, #0xa90]
    mov r0, #0x1
    ldmia sp!, {pc}
.L_50:
    mov r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a0c
