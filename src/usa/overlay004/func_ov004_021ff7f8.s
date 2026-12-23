; func_ov004_021ff7f8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a2c
        .extern func_0209a970
        .global func_ov004_021ff7f8
        .arm
func_ov004_021ff7f8:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r0, [r0]
    cmp r0, #0x0
    beq .L_50
    ldr r0, _LIT1
    ldrh r0, [r0]
    and r0, r0, #0x8000
    movs r0, r0, asr #0xf
    addne sp, sp, #0x4
    ldmneia sp!, {pc}
    mov r0, #0x1
    bl func_0209a970
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x0
    strneb r1, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_50:
    ldr r0, _LIT1
    ldrh r0, [r0]
    and r0, r0, #0x8000
    movs r0, r0, asr #0xf
    addeq sp, sp, #0x4
    ldmeqia sp!, {pc}
    mov r0, #0x0
    bl func_0209a970
    cmp r0, #0x0
    ldrne r0, _LIT0
    movne r1, #0x1
    strneb r1, [r0]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a2c
_LIT1: .word 0x027fffa8
