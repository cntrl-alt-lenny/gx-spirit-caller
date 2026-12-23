; func_ov004_021f7d44 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_02094500
        .extern func_02094688
        .extern func_020acd0c
        .global func_ov004_021f7d44
        .arm
func_ov004_021f7d44:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x4
    mov sl, r0
    mov r9, r1
    add r0, sp, #0x0
    mov r1, #0x0
    mov r2, #0x4
    bl func_02094500
    mov r8, #0x0
    mov r7, r8
    add r6, sp, #0x0
    mov fp, r8
    mov r4, #0x20
    mov r5, #0x3
.L_38:
    mov r1, r6
    mov r2, r5
    add r0, sl, r7
    bl func_02094688
    mov r2, fp
    mov r1, r6
.L_50:
    ldrb r0, [r1]
    cmp r0, #0x0
    bne .L_6c
    add r2, r2, #0x1
    cmp r2, #0x3
    strb r4, [r1], #0x1
    blt .L_50
.L_6c:
    mov r0, r6
    bl func_020acd0c
    strb r0, [r9, r8]
    add r8, r8, #0x1
    cmp r8, #0x4
    add r7, r7, #0x3
    blt .L_38
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
