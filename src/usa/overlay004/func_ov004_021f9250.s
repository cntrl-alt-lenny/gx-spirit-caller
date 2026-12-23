; func_ov004_021f9250 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220969c
        .extern data_ov004_022939dc
        .extern func_ov004_021f916c
        .extern func_ov004_021fdf18
        .extern func_ov004_021fdfc4
        .extern func_ov004_0220086c
        .global func_ov004_021f9250
        .arm
func_ov004_021f9250:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0, #0x8]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fdf18
    ldr r6, _LIT1
    ldr r1, [sp]
    ldrh r0, [r6, #0x8]
    add r1, r1, #0x8
    str r1, [sp]
    cmp r1, r0
    blt .L_4c
    cmp r1, #0x100
    ble .L_8c
.L_4c:
    ldr r4, _LIT0
    ldr r5, _LIT1
    mov r7, #0x2
    mvn r6, #0x0
.L_5c:
    add r0, r5, r7, lsl #0x2
    ldr r1, [r4]
    ldrh r3, [r0, #0x2]
    ldr r0, [r1, r7, lsl #0x2]
    ldr r2, [sp]
    mov r1, r6
    bl func_ov004_021fdfc4
    add r7, r7, #0x1
    cmp r7, #0x5
    blt .L_5c
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
.L_8c:
    str r0, [sp]
    mov r8, #0x2
    ldr r5, _LIT0
    mvn r7, #0x0
.L_9c:
    add r0, r6, r8, lsl #0x2
    ldr r1, [r5]
    ldrh r3, [r0, #0x2]
    ldr r0, [r1, r8, lsl #0x2]
    ldr r2, [sp]
    mov r1, r7
    bl func_ov004_021fdfc4
    add r8, r8, #0x1
    cmp r8, #0x5
    blt .L_9c
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_0220086c
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022939dc
_LIT1: .word data_ov004_0220969c
_LIT2: .word func_ov004_021f916c
