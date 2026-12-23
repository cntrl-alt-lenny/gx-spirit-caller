; func_ov004_021e2f14 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208d08
        .extern data_ov004_02208d10
        .extern data_ov004_02208d20
        .extern data_ov004_02293868
        .extern func_ov004_021e3360
        .extern func_ov004_021fdf50
        .extern func_ov004_021fe218
        .extern func_ov004_021fe5c8
        .extern func_ov004_0220084c
        .global func_ov004_021e2f14
        .arm
func_ov004_021e2f14:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x4
    ldr r4, _LIT0
    str r0, [sp]
    ldr r1, [r4]
    ldrh r0, [r1, #0x14]
    add r0, r0, #0x1
    strh r0, [r1, #0x14]
    ldr r1, [r4]
    ldrh r0, [r1, #0x14]
    cmp r0, #0x10
    addcc sp, sp, #0x4
    ldmccia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    ldrb r1, [r1, #0x17]
    ldr r0, _LIT1
    mov r9, #0x0
    ldrb sl, [r0, r1]
    cmp sl, #0x0
    ble .L_ac
    mov r7, r9
    mov fp, r9
    mvn r6, #0x0
    mov r5, #0x1
.L_5c:
    ldr r0, [r4]
    ldr r2, _LIT2
    ldrb r3, [r0, #0x17]
    ldr r0, [r0, r9, lsl #0x2]
    mov r1, r7
    add r2, r2, r3, lsl #0x1
    ldrb r8, [r9, r2]
    bl func_ov004_021fe218
    mov r2, r0
    mov r1, r8
    mov r0, fp
    bl func_ov004_021fe5c8
    ldr r0, [r4]
    mov r1, r6
    ldr r0, [r0, r9, lsl #0x2]
    mov r2, r5
    bl func_ov004_021fdf50
    add r9, r9, #0x1
    cmp r9, sl
    blt .L_5c
.L_ac:
    ldr r0, _LIT3
    ldrh r0, [r0, #0x2]
    bl func_ov004_021e3360
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r2, [r1]
    mvn r3, #0x0
    strh r0, [r2, #0x14]
    ldr r2, [r1]
    strb r3, [r2, #0x16]
    ldr r2, [r1]
    ldr r1, [r2, #0x10]
    cmp r1, #0x0
    addeq sp, sp, #0x4
    ldmeqia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
    ldr r1, [sp]
    str r0, [r2, #0x10]
    bl func_ov004_0220084c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_02293868
_LIT1: .word data_ov004_02208d10
_LIT2: .word data_ov004_02208d20
_LIT3: .word data_ov004_02208d08
