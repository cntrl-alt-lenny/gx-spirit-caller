; func_ov004_021fbf74 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_02093a20
        .extern func_ov004_021fbed0
        .extern func_ov004_021fc9b0
        .extern func_ov004_021fc9d0
        .global func_ov004_021fbf74
        .arm
func_ov004_021fbf74:
    stmdb sp!, {lr}
    sub sp, sp, #0xc
    add r0, sp, #0x0
    bl func_02093a20
    ldr r1, _LIT0
    ldrh r0, [sp]
    ldr r3, [r1]
    ldrh r1, [sp, #0x2]
    add r0, r0, r3
    ldr r2, _LIT1
    add r1, r1, r0
    ldrh r3, [sp, #0x4]
    ldr r0, [r2]
    mov ip, #0x0
    add r1, r3, r1
    str r1, [r0, #0x58]
    ldr lr, [r2]
    ldr r0, _LIT2
    ldr r3, [lr, #0x58]
    ldr r1, _LIT3
    mla r0, r3, r0, r1
    str r0, [lr, #0x58]
    ldr r0, [r2]
    mov r3, #0x65
    strh ip, [r0, #0x5c]
    ldr r1, [r2]
    mov r0, #0x3
    strh r3, [r1, #0x5e]
    bl func_ov004_021fc9d0
    mov r0, #0x1
    bl func_ov004_021fbed0
    cmp r0, #0x18
    bne .L_a0
    mov r0, #0x18
    bl func_ov004_021fc9b0
    mov r0, #0x9
    bl func_ov004_021fc9d0
    add sp, sp, #0xc
    mov r0, #0x0
    ldmia sp!, {pc}
.L_a0:
    cmp r0, #0x2
    addeq sp, sp, #0xc
    moveq r0, #0x1
    ldmeqia sp!, {pc}
    bl func_ov004_021fc9b0
    mov r0, #0x9
    bl func_ov004_021fc9d0
    mov r0, #0x0
    add sp, sp, #0xc
    ldmia sp!, {pc}
_LIT0: .word 0x027ffc3c
_LIT1: .word data_ov004_02293a08
_LIT2: .word 0x00010dcd
_LIT3: .word 0x00003039
