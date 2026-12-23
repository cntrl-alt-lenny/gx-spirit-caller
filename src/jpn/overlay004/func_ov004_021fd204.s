; func_ov004_021fd204 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a0c
        .extern func_02093b08
        .extern func_ov004_021fb844
        .extern func_ov004_021fbd44
        .extern func_ov004_021fbf74
        .extern func_ov004_021fc04c
        .global func_ov004_021fd204
        .arm
func_ov004_021fd204:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fc04c
    cmp r0, #0x9
    addls pc, pc, r0, lsl #0x2
    b .L_b0
    b .L_80
    b .L_40
    b .L_b0
    b .L_b4
    b .L_b0
    b .L_b0
    b .L_b0
    b .L_4c
    b .L_b0
    b .L_a4
.L_40:
    bl func_ov004_021fbf74
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_4c:
    bl func_ov004_021fbd44
    ldr r2, _LIT0
    mov ip, #0x0
    ldr r1, [r2]
    mov r3, #0x3
    add r1, r1, #0x600
    strh r0, [r1, #0x4a]
    ldr r0, [r2]
    add sp, sp, #0x4
    str ip, [r0, #0xa98]
    ldr r0, [r2]
    strb r3, [r0, #0xa90]
    ldmia sp!, {pc}
.L_80:
    ldr r0, _LIT0
    mov r3, #0x0
    ldr r2, [r0]
    mov r1, #0x3
    str r3, [r2, #0xa98]
    ldr r0, [r0]
    add sp, sp, #0x4
    strb r1, [r0, #0xa90]
    ldmia sp!, {pc}
.L_a4:
    bl func_ov004_021fb844
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_b0:
    bl func_02093b08
.L_b4:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a0c
