; func_ov004_021fe70c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_0208bca0
        .extern func_020904f4
        .extern func_0209053c
        .extern func_02093b08
        .global func_ov004_021fe70c
        .arm
func_ov004_021fe70c:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov r5, r0
    mov r0, #0x1
    mov r4, r1
    bl func_020904f4
    ldrb r2, [r5, #0x3]
    mov r7, r0
    ldrh r1, [r5]
    add r0, r2, #0x1
    bl func_0208bca0
    ldrb r1, [r5, #0x2]
    mov r6, r0
    cmp r6, r1
    bne .L_40
    bl func_02093b08
.L_40:
    ldrb r1, [r5, #0x3]
    mov r0, r7
    add r1, r5, r1, lsl #0x2
    str r4, [r1, #0x4]
    strb r6, [r5, #0x3]
    bl func_0209053c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
