; func_ov004_021f975c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022098dc
        .extern data_ov004_022098ec
        .extern data_ov004_022098fc
        .extern data_ov004_02293c3c
        .extern func_ov004_021f8be8
        .extern func_ov004_021f8d20
        .extern func_ov004_021f9678
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe330
        .extern func_ov004_021fe7a8
        .extern func_ov004_021ff97c
        .extern func_ov004_02200b60
        .global func_ov004_021f975c
        .arm
func_ov004_021f975c:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    str r0, [sp]
    mov r0, #0x1c
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r1, [sp]
    mov r2, #0x5
    mul r3, r1, r2
    mov sl, #0x0
    ldr r4, _LIT0
    ldr r2, _LIT1
    ldr r1, _LIT2
    str r0, [r4]
    add r9, r2, r3
    add r8, r1, r3
    mov fp, sl
    str sl, [sp, #0x4]
    mov r7, #0x1
    mvn r6, #0x0
    mvn r5, #0x29
.L_54:
    ldrb r1, [r9]
    mov r0, r7
    mov r2, r7
    bl func_ov004_021fe7a8
    ldr r2, [r4]
    mov r1, r6
    str r0, [r2, sl, lsl #0x2]
    ldr r0, [r4]
    mov r2, fp
    ldr r0, [r0, sl, lsl #0x2]
    bl func_ov004_021fe1b0
    ldr r3, _LIT3
    ldr r0, [r4]
    add r3, r3, sl, lsl #0x2
    ldrh r3, [r3, #0x2]
    ldr r0, [r0, sl, lsl #0x2]
    mov r1, r6
    mov r2, r5
    bl func_ov004_021fe224
    ldr r0, [r4]
    ldrb r3, [r8]
    ldr r0, [r0, sl, lsl #0x2]
    ldr r2, [sp, #0x4]
    mov r1, r6
    bl func_ov004_021fe330
    add sl, sl, #0x1
    add r9, r9, #0x1
    add r8, r8, #0x1
    cmp sl, #0x5
    blt .L_54
    mov r0, #0x0
    ldr r1, _LIT4
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200b60
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x14]
    ldr r0, [sp]
    bl func_ov004_021f8d20
    mov r0, #0xd
    bl func_ov004_021f8be8
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02293c3c
_LIT1: .word data_ov004_022098dc
_LIT2: .word data_ov004_022098ec
_LIT3: .word data_ov004_022098fc
_LIT4: .word func_ov004_021f9678
