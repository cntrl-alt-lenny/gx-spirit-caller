; func_ov004_021e7774 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022093e8
        .extern data_ov004_02293b24
        .extern data_ov004_02293b28
        .extern func_02093a20
        .extern func_02093bfc
        .extern func_0209448c
        .extern func_02094688
        .extern func_ov004_021de6f4
        .extern func_ov004_021e768c
        .extern func_ov004_021e7698
        .extern func_ov004_021ff97c
        .global func_ov004_021e7774
        .arm
func_ov004_021e7774:
    stmdb sp!, {lr}
    sub sp, sp, #0x104
    mov r0, #0x26c
    mov r1, #0x4
    bl func_ov004_021ff97c
    ldr r1, _LIT0
    ldr r3, _LIT1
    str r0, [r1]
    mov r0, #0x0
    add r1, sp, #0x0
    mov r2, #0x104
    strb r0, [r3]
    bl func_0209448c
    mov r3, #0x50
    mov r2, #0xc
    ldr r0, _LIT2
    add r1, sp, #0x4
    strb r3, [sp]
    strh r2, [sp, #0x2]
    bl func_02094688
    ldr r0, _LIT0
    mov r2, #0x3
    ldr r1, [r0]
    add ip, sp, #0x0
    strh r2, [r1]
    ldr lr, [r0]
    mov r2, #0x41
    add r3, lr, #0x2
.L_70:
    ldrh r1, [ip], #0x2
    ldrh r0, [ip], #0x2
    subs r2, r2, #0x1
    strh r1, [r3], #0x2
    strh r0, [r3], #0x2
    bne .L_70
    ldr r1, _LIT0
    add r0, lr, #0x100
    mov r3, #0x1
    strh r3, [r0, #0x6]
    ldr r0, [r1]
    mvn r2, #0x0
    add r0, r0, #0x100
    strh r2, [r0, #0x8]
    ldr r0, [r1]
    add r0, r0, #0x100
    strh r3, [r0, #0xa]
    ldr r0, [r1]
    add r0, r0, #0x100
    strh r2, [r0, #0xc]
    ldr r0, [r1]
    add r0, r0, #0x100
    strh r2, [r0, #0xe]
    ldr r0, [r1]
    add r0, r0, #0x110
    bl func_02093a20
    ldr r0, _LIT3
    ldr r1, _LIT4
    bl func_ov004_021de6f4
    cmp r0, #0x0
    addeq sp, sp, #0x104
    ldmeqia sp!, {pc}
    bl func_02093bfc
    add sp, sp, #0x104
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b28
_LIT1: .word data_ov004_02293b24
_LIT2: .word data_ov004_022093e8
_LIT3: .word func_ov004_021e7698
_LIT4: .word func_ov004_021e768c
