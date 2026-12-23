; func_ov004_021fe6d4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c74
        .extern func_ov004_021fe9f0
        .extern func_ov004_021ff97c
        .extern func_ov004_02200204
        .extern func_ov004_02200214
        .extern func_ov004_022002c4
        .extern func_ov004_022002f8
        .global func_ov004_021fe6d4
        .arm
func_ov004_021fe6d4:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    mov r0, #0x450
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr sl, _LIT0
    mov r9, #0x0
    mov r8, r9
    str r0, [sl]
    mov r7, #0x20
    mov r6, #0x10
    mov r5, #0x40
    mov r4, #0x7f
.L_30:
    ldr r1, [sl]
    mov r0, r7
    mov r2, r6
    add r1, r1, r8
    bl func_ov004_021fe9f0
    ldr r1, [sl]
    add r1, r1, r8
    str r0, [r1, #0x224]
    bl func_ov004_022002c4
    ldr r2, [sl]
    mov r1, r5
    add r2, r2, r8
    str r0, [r2, #0x220]
    mov r0, r9
    bl func_ov004_022002f8
    ldr r2, [sl]
    mov r1, r4
    add r2, r2, r8
    str r0, [r2, #0x208]
    mov r0, r9
    bl func_ov004_022002f8
    add r1, r0, #0x8
    ldr r0, [sl]
    add r0, r0, r8
    str r1, [r0, #0x218]
    ldr r0, [sl]
    add r1, r0, r8
    ldr r0, [r1, #0x220]
    add r1, r1, #0x200
    bl func_ov004_02200204
    ldr r0, [sl]
    add r1, r0, r8
    ldr r0, [r1, #0x220]
    add r1, r1, #0x210
    bl func_ov004_02200214
    add r8, r8, #0x228
    add r9, r9, #0x1
    cmp r9, #0x2
    blt .L_30
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293c74
