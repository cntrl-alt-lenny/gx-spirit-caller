; func_ov004_021fa068 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021fdf18
        .extern func_ov004_021fe158
        .extern func_ov004_021fe210
        .global func_ov004_021fa068
        .arm
func_ov004_021fa068:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    mov sl, r0
    mov r9, r1
    bl func_ov004_021fe210
    mov r8, r0
    cmp r8, #0x0
    mov r7, #0x0
    addle sp, sp, #0xc
    ldmleia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    add fp, sp, #0x0
    mov r6, r7
    mov r4, r7
    mov r5, #0x200
.L_38:
    mov r0, sl
    mov r1, r7
    mov r2, fp
    add r3, sp, #0x4
    bl func_ov004_021fdf18
    ldr r0, [sp, #0x4]
    cmp r0, r9
    blt .L_64
    cmp r0, #0xc0
    movlt r2, r6
    blt .L_68
.L_64:
    mov r2, r5
.L_68:
    mov r0, sl
    mov r1, r7
    mov r3, r4
    bl func_ov004_021fe158
    add r7, r7, #0x1
    cmp r7, r8
    blt .L_38
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
