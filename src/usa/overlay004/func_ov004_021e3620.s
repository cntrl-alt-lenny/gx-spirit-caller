; func_ov004_021e3620 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208d40
        .extern data_ov004_0220a1ac
        .extern data_ov004_0229386c
        .extern data_ov004_022938fc
        .extern func_0208fb78
        .extern func_ov004_021e3710
        .extern func_ov004_021e38fc
        .extern func_ov004_021e7cb4
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec2c
        .extern func_ov004_021fef2c
        .global func_ov004_021e3620
        .arm
func_ov004_021e3620:
    stmdb sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x14
    ldr r3, _LIT0
    mov r7, r0
    ldrb r0, [r3]
    mov r6, r1
    mov r5, r2
    cmp r0, #0x0
    addne sp, sp, #0x14
    movne r0, #0x0
    ldmneia sp!, {r4, r5, r6, r7, pc}
    ldr r0, _LIT1
    ldr r1, _LIT2
    bl func_ov004_021e38fc
    ldr r3, _LIT3
    ldr r2, _LIT4
    mov r0, #0x1
    mov r1, #0x0
    str r3, [r2]
    bl func_ov004_021fef2c
    ldr r1, _LIT5
    mov r4, r0
    ldr r0, [r1]
    mov r1, r7
    mov r2, r6
    mov r3, r5
    bl func_ov004_021e7cb4
    mov r5, r0
    bl func_ov004_021e3710
    ldr r3, _LIT6
    mov r1, #0x2
    ldrh r2, [r3, #0x6]
    str r2, [sp]
    str r1, [sp, #0x4]
    str r0, [sp, #0x8]
    str r5, [sp, #0xc]
    mov r0, r4
    ldrh r1, [r3]
    ldrh r2, [r3, #0x2]
    ldrh r3, [r3, #0x4]
    bl func_ov004_021fec2c
    mov r0, r4
    bl func_ov004_021feb4c
    mov r0, #0x1
    ldr r1, _LIT0
    strb r0, [r1]
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, pc}
_LIT0: .word data_ov004_0229386c
_LIT1: .word data_ov004_0220a1ac
_LIT2: .word func_0208fb78
_LIT3: .word 0x01920000
_LIT4: .word 0x04001010
_LIT5: .word data_ov004_022938fc
_LIT6: .word data_ov004_02208d40
