; func_ov004_021f8f5c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220967c
        .extern data_ov004_0220968c
        .extern data_ov004_0220969c
        .extern data_ov004_022939dc
        .extern func_ov004_021f8ac0
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe0d0
        .extern func_ov004_021fe218
        .extern func_ov004_021fe5c8
        .global func_ov004_021f8f5c
        .arm
func_ov004_021f8f5c:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    mov r1, #0x5
    mul r2, r0, r1
    mov sl, #0x0
    str r0, [sp]
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldr r4, _LIT2
    add r9, r1, r2
    add r8, r0, r2
    mov r7, sl
    mov fp, sl
    str sl, [sp, #0x4]
    mov r6, #0x1
    mvn r5, #0x0
.L_40:
    ldr r0, [r4]
    mov r1, r7
    ldr r0, [r0, sl, lsl #0x2]
    bl func_ov004_021fe218
    mov r2, r0
    ldrb r1, [r9]
    mov r0, r6
    bl func_ov004_021fe5c8
    ldr r0, [r4]
    mov r1, r5
    ldr r0, [r0, sl, lsl #0x2]
    mov r2, fp
    bl func_ov004_021fdf50
    ldr r3, _LIT3
    ldr r0, [r4]
    add r3, r3, sl, lsl #0x2
    ldr r1, _LIT3
    mov r2, sl, lsl #0x2
    ldrh r2, [r1, r2]
    ldrh r3, [r3, #0x2]
    ldr r0, [r0, sl, lsl #0x2]
    mov r1, r5
    bl func_ov004_021fdfc4
    ldr r0, [r4]
    ldrb r3, [r8]
    ldr r0, [r0, sl, lsl #0x2]
    ldr r2, [sp, #0x4]
    mov r1, r5
    bl func_ov004_021fe0d0
    add sl, sl, #0x2
    add r9, r9, #0x2
    add r8, r8, #0x2
    cmp sl, #0x5
    blt .L_40
    ldr r0, [sp]
    bl func_ov004_021f8ac0
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_0220967c
_LIT1: .word data_ov004_0220968c
_LIT2: .word data_ov004_022939dc
_LIT3: .word data_ov004_0220969c
