; func_ov004_021f91bc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022098dc
        .extern data_ov004_022098ec
        .extern data_ov004_022098fc
        .extern data_ov004_02293c3c
        .extern func_ov004_021f8d20
        .extern func_ov004_021fe1b0
        .extern func_ov004_021fe224
        .extern func_ov004_021fe330
        .extern func_ov004_021fe478
        .extern func_ov004_021fe828
        .global func_ov004_021f91bc
        .arm
func_ov004_021f91bc:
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
    bl func_ov004_021fe478
    mov r2, r0
    ldrb r1, [r9]
    mov r0, r6
    bl func_ov004_021fe828
    ldr r0, [r4]
    mov r1, r5
    ldr r0, [r0, sl, lsl #0x2]
    mov r2, fp
    bl func_ov004_021fe1b0
    ldr r3, _LIT3
    ldr r0, [r4]
    add r3, r3, sl, lsl #0x2
    ldr r1, _LIT3
    mov r2, sl, lsl #0x2
    ldrh r2, [r1, r2]
    ldrh r3, [r3, #0x2]
    ldr r0, [r0, sl, lsl #0x2]
    mov r1, r5
    bl func_ov004_021fe224
    ldr r0, [r4]
    ldrb r3, [r8]
    ldr r0, [r0, sl, lsl #0x2]
    ldr r2, [sp, #0x4]
    mov r1, r5
    bl func_ov004_021fe330
    add sl, sl, #0x2
    add r9, r9, #0x2
    add r8, r8, #0x2
    cmp sl, #0x5
    blt .L_40
    ldr r0, [sp]
    bl func_ov004_021f8d20
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_022098dc
_LIT1: .word data_ov004_022098ec
_LIT2: .word data_ov004_02293c3c
_LIT3: .word data_ov004_022098fc
