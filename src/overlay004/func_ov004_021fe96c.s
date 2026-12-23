; func_ov004_021fe96c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_0208bd88
        .extern func_020905dc
        .extern func_02090624
        .extern func_02093bfc
        .global func_ov004_021fe96c
        .arm
func_ov004_021fe96c:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov r5, r0
    mov r0, #0x1
    mov r4, r1
    bl func_020905dc
    ldrb r2, [r5, #0x3]
    mov r7, r0
    ldrh r1, [r5]
    add r0, r2, #0x1
    bl func_0208bd88
    ldrb r1, [r5, #0x2]
    mov r6, r0
    cmp r6, r1
    bne .L_40
    bl func_02093bfc
.L_40:
    ldrb r1, [r5, #0x3]
    mov r0, r7
    add r1, r5, r1, lsl #0x2
    str r4, [r1, #0x4]
    strb r6, [r5, #0x3]
    bl func_02090624
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
