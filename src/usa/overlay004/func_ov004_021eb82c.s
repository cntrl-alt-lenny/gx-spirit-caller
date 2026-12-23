; func_ov004_021eb82c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209248
        .extern data_ov004_02293930
        .extern data_ov004_02293934
        .extern func_02094398
        .extern func_020943b0
        .extern func_ov004_021e7744
        .extern func_ov004_021e80a4
        .extern func_ov004_021e80cc
        .extern func_ov004_021eb47c
        .extern func_ov004_021eb754
        .extern func_ov004_021eb790
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec2c
        .extern func_ov004_021fef2c
        .global func_ov004_021eb82c
        .arm
func_ov004_021eb82c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x2c
    bl func_ov004_021e80a4
    mov r5, r0
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021fef2c
    ldr r2, _LIT0
    mov r3, #0x0
    ldr r1, _LIT1
    mov r4, r0
    strb r3, [r2]
    strb r3, [r1]
    bl func_ov004_021eb790
    mov r0, #0x0
    add r1, sp, #0x10
    mov r2, #0x16
    bl func_02094398
    ldrb r2, [r5, #0x1]
    add r0, r5, #0x2
    add r1, sp, #0x10
    mov r2, r2, lsl #0x1
    bl func_020943b0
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
    bl func_ov004_021fec2c
    mov r0, r4
    bl func_ov004_021feb4c
    ldr r0, _LIT3
    bl func_ov004_021e80cc
    ldr r0, _LIT4
    bl func_ov004_021e7744
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293934
_LIT1: .word data_ov004_02293930
_LIT2: .word data_ov004_02209248
_LIT3: .word func_ov004_021eb47c
_LIT4: .word func_ov004_021eb754
