; func_ov004_021f94fc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220967c
        .extern data_ov004_0220968c
        .extern data_ov004_0220969c
        .extern data_ov004_022939dc
        .extern func_ov004_021f8988
        .extern func_ov004_021f8ac0
        .extern func_ov004_021f9418
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe0d0
        .extern func_ov004_021fe548
        .extern func_ov004_021ff71c
        .extern func_ov004_02200900
        .global func_ov004_021f94fc
        .arm
func_ov004_021f94fc:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0xc
    str r0, [sp]
    mov r0, #0x1c
    mov r1, #0x4
    bl func_ov004_021ff71c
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
    bl func_ov004_021fe548
    ldr r2, [r4]
    mov r1, r6
    str r0, [r2, sl, lsl #0x2]
    ldr r0, [r4]
    mov r2, fp
    ldr r0, [r0, sl, lsl #0x2]
    bl func_ov004_021fdf50
    ldr r3, _LIT3
    ldr r0, [r4]
    add r3, r3, sl, lsl #0x2
    ldrh r3, [r3, #0x2]
    ldr r0, [r0, sl, lsl #0x2]
    mov r1, r6
    mov r2, r5
    bl func_ov004_021fdfc4
    ldr r0, [r4]
    ldrb r3, [r8]
    ldr r0, [r0, sl, lsl #0x2]
    ldr r2, [sp, #0x4]
    mov r1, r6
    bl func_ov004_021fe0d0
    add sl, sl, #0x1
    add r9, r9, #0x1
    add r8, r8, #0x1
    cmp sl, #0x5
    blt .L_54
    mov r0, #0x0
    ldr r1, _LIT4
    mov r2, r0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT0
    ldr r1, [r1]
    str r0, [r1, #0x14]
    ldr r0, [sp]
    bl func_ov004_021f8ac0
    mov r0, #0xd
    bl func_ov004_021f8988
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_022939dc
_LIT1: .word data_ov004_0220967c
_LIT2: .word data_ov004_0220968c
_LIT3: .word data_ov004_0220969c
_LIT4: .word func_ov004_021f9418
