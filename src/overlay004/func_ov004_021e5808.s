; func_ov004_021e5808 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209044
        .extern data_ov004_02293b1c
        .extern func_ov004_021e4934
        .extern func_ov004_021e4b78
        .extern func_ov004_021e57e8
        .extern func_ov004_021fe178
        .extern func_ov004_02200acc
        .global func_ov004_021e5808
        .arm
func_ov004_021e5808:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    add r2, sp, #0x0
    ldr r0, [r0, #0xfc]
    add r3, sp, #0x4
    mov r1, #0x0
    bl func_ov004_021fe178
    ldr r0, _LIT1
    ldr r2, [sp, #0x4]
    ldrh r1, [r0, #0x2]
    sub r2, r2, #0xc
    str r2, [sp, #0x4]
    cmp r2, r1
    ble .L_60
    ldr r0, _LIT0
    mov r1, #0x4
    ldr r0, [r0]
    ldrb r0, [r0, #0x11d]
    bl func_ov004_021e4b78
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_60:
    ldr r0, _LIT0
    mov r2, r1
    ldr r0, [r0]
    mov r1, #0x4
    ldrb r0, [r0, #0x11d]
    bl func_ov004_021e4b78
    bl func_ov004_021e4934
    ldr r1, _LIT2
    mov r0, r4
    bl func_ov004_02200acc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b1c
_LIT1: .word data_ov004_02209044
_LIT2: .word func_ov004_021e57e8
