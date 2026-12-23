; func_ov004_021e3bf8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b10
        .extern func_ov004_021e3bb8
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe7a8
        .global func_ov004_021e3bf8
        .arm
func_ov004_021e3bf8:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    mov sl, r0
    mov fp, r1
    str r2, [sp]
    str r3, [sp, #0x4]
    mov r9, #0x6
    bl func_ov004_021e3bb8
    mov r8, #0x0
    ldr r4, _LIT0
    mov r7, r8
    mov r6, #0x1
    mvn r5, #0x0
.L_34:
    mov r0, r7
    mov r1, r9
    mov r2, r6
    bl func_ov004_021fe7a8
    ldr r2, [r4]
    mov r1, r5
    str r0, [r2, r8, lsl #0x2]
    ldr r0, [r4]
    mov r2, r6
    ldr r0, [r0, r8, lsl #0x2]
    bl func_ov004_021fe1b0
    add r8, r8, #0x1
    cmp r8, #0x4
    add r9, r9, #0x1
    blt .L_34
    ldr r0, _LIT0
    ldr r3, [sp]
    ldr r0, [r0]
    mov r2, sl
    ldr r0, [r0]
    mvn r1, #0x0
    bl func_ov004_021fe224
    ldr r0, _LIT0
    ldr r3, [sp]
    ldr r0, [r0]
    mov r2, fp
    ldr r0, [r0, #0x4]
    mvn r1, #0x0
    bl func_ov004_021fe224
    ldr r0, _LIT0
    ldr r3, [sp, #0x4]
    ldr r0, [r0]
    mov r2, sl
    ldr r0, [r0, #0x8]
    mvn r1, #0x0
    bl func_ov004_021fe224
    ldr r0, _LIT0
    ldr r3, [sp, #0x4]
    ldr r0, [r0]
    mov r2, fp
    ldr r0, [r0, #0xc]
    mvn r1, #0x0
    bl func_ov004_021fe224
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02293b10
