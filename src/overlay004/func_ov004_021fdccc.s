; func_ov004_021fdccc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_020a7440
        .extern func_020aaddc
        .global func_ov004_021fdccc
        .arm
func_ov004_021fdccc:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x4
    mov r6, r1
    mov r7, r0
    mov r5, r2
    bl func_020aaddc
    mov r4, r0
    mov r0, r6
    bl func_020aaddc
    cmp r4, r5
    blt .L_34
    cmp r0, r5
    bge .L_40
.L_34:
    add sp, sp, #0x4
    mov r0, #0x0
    ldmia sp!, {r4, r5, r6, r7, pc}
.L_40:
    sub r1, r0, r5
    sub r3, r4, r5
    mov r2, r5
    add r0, r7, r3
    add r1, r6, r1
    bl func_020a7440
    cmp r0, #0x0
    moveq r0, #0x1
    movne r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, pc}
