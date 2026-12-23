; func_ov004_021fa130 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c44
        .extern func_ov004_021fa020
        .extern func_ov004_021fa0d4
        .extern func_ov004_021fa354
        .extern func_ov004_021fe178
        .extern func_ov004_02200acc
        .global func_ov004_021fa130
        .arm
func_ov004_021fa130:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fe178
    ldr r0, [sp, #0x4]
    add r0, r0, #0xc
    str r0, [sp, #0x4]
    bl func_ov004_021fa354
    ldr r0, [sp, #0x4]
    cmp r0, #0xc0
    addlt sp, sp, #0x8
    ldmltia sp!, {r4, pc}
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1e]
    cmp r0, #0x0
    beq .L_70
    ldr r1, _LIT1
    mov r0, r4
    bl func_ov004_02200acc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_70:
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_02200acc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c44
_LIT1: .word func_ov004_021fa0d4
_LIT2: .word func_ov004_021fa020
