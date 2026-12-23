; func_ov004_02200420 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a54
        .extern func_ov004_021fe790
        .extern func_ov004_021ff71c
        .extern func_ov004_021fffa4
        .extern func_ov004_021fffb4
        .extern func_ov004_02200064
        .global func_ov004_02200420
        .arm
func_ov004_02200420:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}
    mov r0, #0x340
    mov r1, #0x4
    bl func_ov004_021ff71c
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
    bl func_ov004_021fe790
    ldr r1, [r4]
    add r1, r1, r9
    str r0, [r1, #0x19c]
    bl func_ov004_02200064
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
    bl func_ov004_021fffa4
    ldr r0, [r4]
    add r1, r0, r9
    ldr r0, [r1, #0x198]
    add r1, r1, #0x18c
    bl func_ov004_021fffb4
    add sl, sl, #0x1
    cmp sl, #0x2
    add r9, r9, #0x1a0
    blt .L_30
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, pc}
_LIT0: .word data_ov004_02293a54
