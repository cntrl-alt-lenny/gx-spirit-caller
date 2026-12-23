; func_ov004_021fc564 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_0209f310
        .extern func_ov004_021fc408
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fc564
        .arm
func_ov004_021fc564:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x40]
    sub r0, r0, #0x4
    cmp r0, #0x2
    addls sp, sp, #0xc
    movls r0, #0x1
    ldmlsia sp!, {pc}
    mov r0, #0x4
    bl func_ov004_021fc9d0
    ldr r0, _LIT0
    mov ip, #0x1
    ldr lr, [r0]
    ldr r2, _LIT1
    add r3, lr, #0x1000
    ldr r1, [r3, #0x2a0]
    ldr r0, _LIT2
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    str r1, [sp]
    str ip, [sp, #0x4]
    ldr r3, [r3, #0x2a4]
    add r1, lr, r2
    mov r2, r3, lsl #0x10
    mov r2, r2, lsr #0x10
    add r3, lr, #0xf80
    bl func_0209f310
    cmp r0, #0x2
    addeq sp, sp, #0xc
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fc9b0
    mov r0, #0x0
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a08
_LIT1: .word 0x00001060
_LIT2: .word func_ov004_021fc408
