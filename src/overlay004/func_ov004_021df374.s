; func_ov004_021df374 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021df3b0
        .global func_ov004_021df374
        .thumb
func_ov004_021df374:
    push {r4, r5, r6, r7, lr}
    sub sp, #0x4
    str r0, [sp]
    add r6, r1, #0x0
    lsl r5, r0, #0x0
    mov r4, #0x0
    add r7, r4, #0x0
.L_e:
    add r0, r5, #0x0
    ldrsb r1, [r6, r7]
    add r6, r6, #0x1
    bl func_ov004_021df3b0
    add r1, r5, r0
    add r5, r1, #0x0
    cmp r4, #0x5
    bge .L_26
    add r5, r1, #0x1
    mov r0, #0x3a
    strb r0, [r1]
.L_26:
    add r4, r4, #0x1
    cmp r4, #0x6
    blt .L_e
    mov r0, #0x0
    strb r0, [r5]
    ldr r0, [sp]
    sub r0, r5, r0
    add sp, #0x4
    pop {r4, r5, r6, r7}
    pop {r3}
    bx r3
