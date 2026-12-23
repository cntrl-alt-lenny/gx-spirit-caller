; func_ov004_021f5df8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c0c
        .extern func_ov004_021e78b8
        .extern func_ov004_021e78e0
        .extern func_ov004_021e7958
        .extern func_ov004_021e8698
        .extern func_ov004_021f5f34
        .global func_ov004_021f5df8
        .arm
func_ov004_021f5df8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r1, [r0]
    add r1, r1, #0x1
    strb r1, [r0]
    ldrb r0, [r0]
    cmp r0, #0xb4
    addcc sp, sp, #0x4
    ldmccia sp!, {pc}
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e78e0
    bl func_ov004_021e78b8
    cmp r0, #0x0
    beq .L_64
    cmp r0, #0x1
    bne .L_64
    ldr r0, [sp]
    cmp r0, #0x0
    beq .L_64
    ldr r0, _LIT1
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_64:
    ldr r0, _LIT2
    bl func_ov004_021e7958
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c0c
_LIT1: .word func_ov004_021e8698
_LIT2: .word func_ov004_021f5f34
