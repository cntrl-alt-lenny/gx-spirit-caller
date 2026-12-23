; func_ov004_021e5954 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220906c
        .extern data_ov004_02293b1c
        .extern func_ov004_021e4b78
        .extern func_ov004_021e58a4
        .extern func_ov004_02200acc
        .global func_ov004_021e5954
        .arm
func_ov004_021e5954:
    stmdb sp!, {r4, lr}
    sub sp, sp, #0x8
    ldr r1, _LIT0
    ldr r2, _LIT1
    ldr lr, [r1]
    ldr r1, _LIT2
    ldr ip, [lr, #0x90]
    ldrh r3, [r2, #0x62]
    ldr r2, [ip]
    mov r4, r0
    and r0, r2, r1
    mov r0, r0, lsr #0x10
    str r0, [sp]
    ldr r0, [ip]
    and r0, r0, #0xff
    sub r2, r0, #0xc
    str r0, [sp, #0x4]
    str r2, [sp, #0x4]
    cmp r2, r3
    ble .L_64
    ldrb r0, [lr, #0x11d]
    mov r1, #0x2
    bl func_ov004_021e4b78
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
.L_64:
    ldrb r0, [lr, #0x11d]
    mov r2, r3
    mov r1, #0x2
    bl func_ov004_021e4b78
    ldr r0, _LIT0
    mov r1, #0x3
    ldr r0, [r0]
    mov r2, #0xc0
    ldrb r0, [r0, #0x11d]
    bl func_ov004_021e4b78
    ldr r1, _LIT3
    mov r0, r4
    bl func_ov004_02200acc
    add sp, sp, #0x8
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b1c
_LIT1: .word data_ov004_0220906c
_LIT2: .word 0x01ff0000
_LIT3: .word func_ov004_021e58a4
