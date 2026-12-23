; func_ov004_021eba40 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022094a8
        .extern data_ov004_02293b90
        .extern data_ov004_02293b94
        .extern func_0209448c
        .extern func_020944a4
        .extern func_ov004_021e7958
        .extern func_ov004_021e82b8
        .extern func_ov004_021e82e0
        .extern func_ov004_021eb690
        .extern func_ov004_021eb968
        .extern func_ov004_021eb9a4
        .extern func_ov004_021fedac
        .extern func_ov004_021fee8c
        .extern func_ov004_021ff18c
        .global func_ov004_021eba40
        .arm
func_ov004_021eba40:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x2c
    bl func_ov004_021e82b8
    mov r5, r0
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021ff18c
    ldr r2, _LIT0
    mov r3, #0x0
    ldr r1, _LIT1
    mov r4, r0
    strb r3, [r2]
    strb r3, [r1]
    bl func_ov004_021eb9a4
    mov r0, #0x0
    add r1, sp, #0x10
    mov r2, #0x16
    bl func_0209448c
    ldrb r2, [r5, #0x1]
    add r0, r5, #0x2
    add r1, sp, #0x10
    mov r2, r2, lsl #0x1
    bl func_020944a4
    ldr r0, _LIT2
    mov lr, #0x2
    ldrh r2, [r0, #0x2]
    ldrh r5, [r0, #0x6]
    ldrh r1, [r0]
    mov ip, #0x480
    sub r5, r5, r2
    str r5, [sp]
    str lr, [sp, #0x4]
    add r3, sp, #0x10
    str ip, [sp, #0x8]
    str r3, [sp, #0xc]
    ldrh r3, [r0, #0x4]
    mov r0, r4
    sub r3, r3, r1
    bl func_ov004_021fee8c
    mov r0, r4
    bl func_ov004_021fedac
    ldr r0, _LIT3
    bl func_ov004_021e82e0
    ldr r0, _LIT4
    bl func_ov004_021e7958
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293b94
_LIT1: .word data_ov004_02293b90
_LIT2: .word data_ov004_022094a8
_LIT3: .word func_ov004_021eb690
_LIT4: .word func_ov004_021eb968
