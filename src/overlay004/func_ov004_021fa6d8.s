; func_ov004_021fa6d8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022099de
        .extern data_ov004_02293c44
        .extern func_ov004_021fa354
        .extern func_ov004_021fa508
        .extern func_ov004_021fa580
        .extern func_ov004_021fe178
        .extern func_ov004_02200aac
        .extern func_ov004_02200b60
        .global func_ov004_021fa6d8
        .arm
func_ov004_021fa6d8:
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
    ldr r1, _LIT0
    sub r0, r0, #0xc
    ldr r1, [r1]
    str r0, [sp, #0x4]
    ldrb r2, [r1, #0x1c]
    ldr r1, _LIT1
    mov r2, r2, lsl #0x2
    ldrh r1, [r1, r2]
    cmp r0, r1
    ble .L_60
    bl func_ov004_021fa354
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_60:
    mov r0, r1
    bl func_ov004_021fa354
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x1c]
    cmp r0, #0x5
    bne .L_a0
    mov r0, #0x0
    ldr r1, _LIT2
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x14]
    b .L_c0
.L_a0:
    mov r0, #0x0
    ldr r1, _LIT3
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x14]
.L_c0:
    mov r1, r4
    mov r0, #0x1
    bl func_ov004_02200aac
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c44
_LIT1: .word data_ov004_022099de
_LIT2: .word func_ov004_021fa508
_LIT3: .word func_ov004_021fa580
