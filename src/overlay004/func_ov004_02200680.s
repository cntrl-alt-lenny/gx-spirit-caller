; func_ov004_02200680 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cb4
        .extern func_ov004_021fe9f0
        .extern func_ov004_021ff97c
        .extern func_ov004_02200204
        .extern func_ov004_02200214
        .extern func_ov004_022002c4
        .global func_ov004_02200680
        .arm
func_ov004_02200680:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    mov r0, #0x340
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r4, _LIT0
    mov sl, #0x0
    mov r9, sl
    str r0, [r4]
    mov r8, #0x20
    mov r7, #0xc
    mov r6, #0x300
    mov r5, #0x400
.L_30:
    ldr r1, [r4]
    mov r0, r8
    mov r2, r7
    add r1, r1, r9
    bl func_ov004_021fe9f0
    ldr r1, [r4]
    add r1, r1, r9
    str r0, [r1, #0x19c]
    bl func_ov004_022002c4
    ldr r1, [r4]
    add r1, r1, r9
    str r0, [r1, #0x198]
    ldr r0, [r4]
    add r0, r0, r9
    add r0, r0, #0x100
    strh r6, [r0, #0x88]
    ldr r0, [r4]
    add r0, r0, r9
    add r0, r0, #0x100
    strh r5, [r0, #0x94]
    ldr r0, [r4]
    add r1, r0, r9
    ldr r0, [r1, #0x198]
    add r1, r1, #0x180
    bl func_ov004_02200204
    ldr r0, [r4]
    add r1, r0, r9
    ldr r0, [r1, #0x198]
    add r1, r1, #0x18c
    bl func_ov004_02200214
    add sl, sl, #0x1
    cmp sl, #0x2
    add r9, r9, #0x1a0
    blt .L_30
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293cb4
