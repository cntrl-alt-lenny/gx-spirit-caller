; func_ov004_021fdfc8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern OS_SPrintf
        .extern data_ov004_02209a34
        .extern data_ov004_0220b4b8
        .extern data_ov004_0220b4d0
        .extern data_ov004_02293c70
        .extern func_02090868
        .extern func_02093bfc
        .extern func_02097238
        .extern func_020973fc
        .extern func_020975f0
        .extern func_02097700
        .extern func_02097810
        .extern func_02097dc4
        .extern func_02097f10
        .extern func_02097ff0
        .extern func_02098038
        .extern func_02098388
        .extern func_ov004_021fde68
        .extern func_ov004_021fde80
        .extern func_ov004_021fdec4
        .extern func_ov004_021fe9f0
        .extern func_ov004_021ff97c
        .extern func_ov004_021ff9a0
        .global func_ov004_021fdfc8
        .arm
func_ov004_021fdfc8:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0xe8
    mov r0, #0xe8
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r1, _LIT0
    str r0, [r1]
    add r0, sp, #0x20
    bl func_02098388
    ldr r1, _LIT1
    add r0, sp, #0x20
    bl func_02098038
    cmp r0, #0x0
    bne .L_3c
    bl func_02093bfc
.L_3c:
    bl func_02090868
    ldr r2, _LIT0
    add r1, sp, #0x10
    ldr r3, [r2]
    mov r2, #0x8
    strh r0, [r3, #0xe4]
    add r0, sp, #0x20
    ldr r4, [sp, #0x44]
    bl func_02097f10
    add r0, sp, #0x20
    add r1, sp, #0x18
    mov r2, #0x8
    bl func_02097f10
    add r0, sp, #0x20
    bl func_02097ff0
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x88
    bl func_02097810
    ldr r0, _LIT0
    ldr r1, _LIT2
    ldr r0, [r0]
    mov r2, #0x3
    add r0, r0, #0x88
    bl func_02097700
    cmp r0, #0x0
    bne .L_ac
    bl func_02093bfc
.L_ac:
    ldr r0, _LIT0
    ldr r1, _LIT3
    ldr r0, [r0]
    ldr r2, _LIT4
    add r0, r0, #0x88
    bl func_02097238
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
    bl func_020975f0
    cmp r0, #0x0
    bne .L_10c
    bl func_02093bfc
.L_10c:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    mov r2, r1
    add r0, r0, #0x88
    bl func_020973fc
    mov r1, #0x4
    mov r4, r0
    bl func_ov004_021ff9a0
    ldr r1, _LIT0
    mov r2, r4
    ldr r3, [r1]
    str r0, [r3]
    ldr r0, [r1]
    ldr r1, [r0], #0x88
    bl func_020973fc
    ldr r1, _LIT0
    mov r0, #0x20
    ldr r1, [r1]
    mov r2, #0x4
    add r1, r1, #0x4
    bl func_ov004_021fe9f0
    ldr r2, _LIT0
    ldr r1, _LIT7
    ldr r3, [r2]
    ldr r2, _LIT2
    str r0, [r3, #0x84]
    add r0, sp, #0x68
    bl OS_SPrintf
    add r0, sp, #0x68
    bl func_02097dc4
    add sp, sp, #0xe8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c70
_LIT1: .word data_ov004_0220b4b8
_LIT2: .word data_ov004_02209a34
_LIT3: .word func_ov004_021fdec4
_LIT4: .word 0x00000602
_LIT5: .word func_ov004_021fde80
_LIT6: .word func_ov004_021fde68
_LIT7: .word data_ov004_0220b4d0
