; func_ov004_021fd464 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_02093bfc
        .extern func_ov004_021fbaa4
        .extern func_ov004_021fbfa4
        .extern func_ov004_021fc1d4
        .extern func_ov004_021fc2ac
        .global func_ov004_021fd464
        .arm
func_ov004_021fd464:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_ov004_021fc2ac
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
    bl func_ov004_021fc1d4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_4c:
    bl func_ov004_021fbfa4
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
    bl func_ov004_021fbaa4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_b0:
    bl func_02093bfc
.L_b4:
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c6c
