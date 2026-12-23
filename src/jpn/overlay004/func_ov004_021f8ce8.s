; func_ov004_021f8ce8 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220969c
        .extern data_ov004_022939dc
        .extern func_ov004_021f8c10
        .extern func_ov004_021fdf18
        .extern func_ov004_021fdfc4
        .extern func_ov004_0220086c
        .global func_ov004_021f8ce8
        .arm
func_ov004_021f8ce8:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0, #0x8]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fdf18
    ldr r4, _LIT1
    ldr r1, [sp]
    ldrh r0, [r4, #0x4]
    sub r1, r1, #0x8
    str r1, [sp]
    cmp r1, r0
    ble .L_80
    ldr r5, _LIT0
    mov r7, #0x2
    mvn r6, #0x0
.L_50:
    add r0, r4, r7, lsl #0x2
    ldr r1, [r5]
    ldrh r3, [r0, #0x2]
    ldr r0, [r1, r7, lsl #0x2]
    ldr r2, [sp]
    mov r1, r6
    bl func_ov004_021fdfc4
    add r7, r7, #0x1
    cmp r7, #0x5
    blt .L_50
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_80:
    str r0, [sp]
    mov r8, #0x2
    ldr r6, _LIT0
    mvn r7, #0x0
.L_90:
    add r0, r4, r8, lsl #0x2
    ldr r1, [r6]
    ldrh r3, [r0, #0x2]
    ldr r0, [r1, r8, lsl #0x2]
    ldr r2, [sp]
    mov r1, r7
    bl func_ov004_021fdfc4
    add r8, r8, #0x1
    cmp r8, #0x5
    blt .L_90
    ldr r1, _LIT2
    mov r0, r5
    bl func_ov004_0220086c
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022939dc
_LIT1: .word data_ov004_0220969c
_LIT2: .word func_ov004_021f8c10
