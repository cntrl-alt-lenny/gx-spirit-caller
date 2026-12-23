; func_ov004_021fdd68 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern OS_SPrintf
        .extern data_ov004_022097d4
        .extern data_ov004_0220b258
        .extern data_ov004_0220b270
        .extern data_ov004_02293a10
        .extern func_02090780
        .extern func_02093b08
        .extern func_02097144
        .extern func_02097308
        .extern func_020974fc
        .extern func_0209760c
        .extern func_0209771c
        .extern func_02097cd0
        .extern func_02097e1c
        .extern func_02097efc
        .extern func_02097f44
        .extern func_02098294
        .extern func_ov004_021fdc08
        .extern func_ov004_021fdc20
        .extern func_ov004_021fdc64
        .extern func_ov004_021fe790
        .extern func_ov004_021ff71c
        .extern func_ov004_021ff740
        .global func_ov004_021fdd68
        .arm
func_ov004_021fdd68:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0xe8
    mov r0, #0xe8
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r1, _LIT0
    str r0, [r1]
    add r0, sp, #0x20
    bl func_02098294
    ldr r1, _LIT1
    add r0, sp, #0x20
    bl func_02097f44
    cmp r0, #0x0
    bne .L_3c
    bl func_02093b08
.L_3c:
    bl func_02090780
    ldr r2, _LIT0
    add r1, sp, #0x10
    ldr r3, [r2]
    mov r2, #0x8
    strh r0, [r3, #0xe4]
    add r0, sp, #0x20
    ldr r4, [sp, #0x44]
    bl func_02097e1c
    add r0, sp, #0x20
    add r1, sp, #0x18
    mov r2, #0x8
    bl func_02097e1c
    add r0, sp, #0x20
    bl func_02097efc
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x88
    bl func_0209771c
    ldr r0, _LIT0
    ldr r1, _LIT2
    ldr r0, [r0]
    mov r2, #0x3
    add r0, r0, #0x88
    bl func_0209760c
    cmp r0, #0x0
    bne .L_ac
    bl func_02093b08
.L_ac:
    ldr r0, _LIT0
    ldr r1, _LIT3
    ldr r0, [r0]
    ldr r2, _LIT4
    add r0, r0, #0x88
    bl func_02097144
    ldr r0, [sp, #0x10]
    ldr r1, _LIT5
    str r0, [sp]
    ldr r2, [sp, #0x14]
    ldr r0, _LIT6
    str r2, [sp, #0x4]
    str r1, [sp, #0x8]
    str r0, [sp, #0xc]
    ldr r0, _LIT0
    ldr r2, [sp, #0x18]
    ldr r0, [r0]
    ldr r3, [sp, #0x1c]
    mov r1, r4
    add r0, r0, #0x88
    bl func_020974fc
    cmp r0, #0x0
    bne .L_10c
    bl func_02093b08
.L_10c:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, r1
    add r0, r0, #0x88
    bl func_02097308
    mov r1, #0x4
    mov r4, r0
    bl func_ov004_021ff740
    ldr r1, _LIT0
    mov r2, r4
    ldr r3, [r1]
    str r0, [r3]
    ldr r0, [r1]
    ldr r1, [r0], #0x88
    bl func_02097308
    ldr r1, _LIT0
    mov r0, #0x20
    ldr r1, [r1]
    mov r2, #0x4
    add r1, r1, #0x4
    bl func_ov004_021fe790
    ldr r2, _LIT0
    ldr r1, _LIT7
    ldr r3, [r2]
    ldr r2, _LIT2
    str r0, [r3, #0x84]
    add r0, sp, #0x68
    bl OS_SPrintf
    add r0, sp, #0x68
    bl func_02097cd0
    add sp, sp, #0xe8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a10
_LIT1: .word data_ov004_0220b258
_LIT2: .word data_ov004_022097d4
_LIT3: .word func_ov004_021fdc64
_LIT4: .word 0x00000602
_LIT5: .word func_ov004_021fdc20
_LIT6: .word func_ov004_021fdc08
_LIT7: .word data_ov004_0220b270
