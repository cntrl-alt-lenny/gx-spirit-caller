; func_ov004_021f5c08 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern Copy32
        .extern data_ov004_02209868
        .extern func_0203cb0c
        .extern func_0203cd38
        .extern func_02093bfc
        .extern func_ov004_021e78e0
        .extern func_ov004_021f59b4
        .extern func_ov004_021f8b00
        .extern func_ov004_02200b60
        .global func_ov004_021f5c08
        .arm
func_ov004_021f5c08:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x10
    bl func_ov004_021f8b00
    mov r4, r0
    ldr r0, _LIT0
    add r1, sp, #0x4
    mov r2, #0xc
    bl Copy32
    add r1, sp, #0x0
    mov r0, #0x0
    bl func_ov004_021e78e0
    ldr r0, [sp]
    cmp r0, #0x2
    moveq r0, #0x4
    streqb r0, [sp, #0xe]
    ldrneb r0, [r4, #0xf4]
    addne r0, r0, #0x1
    strneb r0, [sp, #0xe]
    add r0, sp, #0x4
    bl func_0203cd38
    cmp r0, #0x0
    bne .L_5c
    bl func_02093bfc
.L_5c:
    ldr r0, [sp]
    cmp r0, #0x0
    bne .L_74
    ldrb r0, [r4, #0xf4]
    mov r1, r4
    bl func_0203cb0c
.L_74:
    mov r0, #0x0
    ldr r1, _LIT1
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    add sp, sp, #0x10
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02209868
_LIT1: .word func_ov004_021f59b4
