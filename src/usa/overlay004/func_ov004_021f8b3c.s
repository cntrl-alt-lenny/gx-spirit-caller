; func_ov004_021f8b3c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_0220969c
        .extern data_ov004_022939dc
        .extern func_ov004_021fdf18
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe224
        .extern func_ov004_021ff6cc
        .extern func_ov004_0220084c
        .global func_ov004_021f8b3c
        .arm
func_ov004_021f8b3c:
    stmdb sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fdf18
    ldr r0, [sp]
    ldr r6, _LIT0
    sub r0, r0, #0x8
    ldr r7, _LIT1
    mov r4, #0x0
    str r0, [sp]
    mvn r8, #0x0
.L_44:
    add r0, r7, r4, lsl #0x2
    ldr r1, [r6]
    ldrh r3, [r0, #0x2]
    ldr r0, [r1, r4, lsl #0x2]
    ldr r2, [sp]
    mov r1, r8
    bl func_ov004_021fdfc4
    add r4, r4, #0x1
    cmp r4, #0x5
    blt .L_44
    ldr r1, [sp]
    ldr r0, _LIT2
    cmp r1, r0
    addgt sp, sp, #0x8
    ldmgtia sp!, {r4, r5, r6, r7, r8, pc}
    cmp r1, #0x100
    addlt sp, sp, #0x8
    ldmltia sp!, {r4, r5, r6, r7, r8, pc}
    mov r1, r5
    mov r0, #0x0
    bl func_ov004_0220084c
    mov r5, #0x0
    ldr r4, _LIT0
.L_a0:
    ldr r0, [r4]
    ldr r0, [r0, r5, lsl #0x2]
    bl func_ov004_021fe224
    add r5, r5, #0x1
    cmp r5, #0x5
    blt .L_a0
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_LIT0: .word data_ov004_022939dc
_LIT1: .word data_ov004_0220969c
_LIT2: .word 0x000001d6
