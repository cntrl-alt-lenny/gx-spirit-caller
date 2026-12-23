; func_ov004_021e3ce4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02208ff0
        .extern data_ov004_02293b10
        .extern func_ov004_021e3bb8
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe7a8
        .global func_ov004_021e3ce4
        .arm
func_ov004_021e3ce4:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x4
    mov r4, r0
    mov fp, r1
    str r2, [sp]
    mov sl, r3
    bl func_ov004_021e3bb8
    ldr r0, _LIT0
    mov r9, #0x0
    add r8, r0, r4, lsl #0x1
    ldr r4, _LIT1
    mov r7, r9
    mov r6, #0x1
    mvn r5, #0x0
.L_38:
    ldrb r1, [r8]
    mov r0, r7
    mov r2, r6
    bl func_ov004_021fe7a8
    ldr r2, [r4]
    mov r1, r5
    str r0, [r2, r9, lsl #0x2]
    ldr r0, [r4]
    mov r2, r6
    ldr r0, [r0, r9, lsl #0x2]
    bl func_ov004_021fe1b0
    add r9, r9, #0x1
    cmp r9, #0x2
    add r8, r8, #0x1
    blt .L_38
    ldr r0, _LIT1
    mov r2, fp
    ldr r0, [r0]
    mov r3, sl
    ldr r0, [r0]
    mvn r1, #0x0
    bl func_ov004_021fe224
    ldr r0, _LIT1
    ldr r2, [sp]
    ldr r0, [r0]
    mov r3, sl
    ldr r0, [r0, #0x4]
    mvn r1, #0x0
    bl func_ov004_021fe224
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02208ff0
_LIT1: .word data_ov004_02293b10
