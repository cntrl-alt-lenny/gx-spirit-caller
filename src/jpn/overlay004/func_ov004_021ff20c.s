; func_ov004_021ff20c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220b278
        .extern data_ov004_02293a24
        .extern func_02080084
        .extern func_ov004_021fdb14
        .extern func_ov004_021fe790
        .extern func_ov004_021ff740
        .global func_ov004_021ff20c
        .arm
func_ov004_021ff20c:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    mov r1, #0x4
    bl func_ov004_021ff740
    mov r4, r0
    ldr r3, _LIT1
    add r1, r4, #0x18
    mov r0, #0x20
    mov r2, #0x38
    str r4, [r3]
    bl func_ov004_021fe790
    ldr r9, _LIT1
    mov r8, #0x0
    ldr r1, [r9]
    mov r7, r8
    str r0, [r1, #0x788]
    ldr r6, _LIT2
    mov r5, r8
    mov r4, #0x4
.L_50:
    ldr r0, [r6, r8, lsl #0x2]
    mov r1, r5
    mov r2, r4
    bl func_ov004_021fdb14
    ldr r1, [r9]
    add r1, r1, r8, lsl #0x2
    str r0, [r1, #0x78c]
    ldr r2, [r9]
    add r0, r2, r8, lsl #0x2
    ldr r1, [r0, #0x78c]
    add r0, r2, r7
    bl func_02080084
    add r8, r8, #0x1
    cmp r8, #0x2
    add r7, r7, #0xc
    blt .L_50
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, pc}
_LIT0: .word 0x00000798
_LIT1: .word data_ov004_02293a24
_LIT2: .word data_ov004_0220b278
