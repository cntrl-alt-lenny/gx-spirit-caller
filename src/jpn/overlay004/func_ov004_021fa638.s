; func_ov004_021fa638 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220970c
        .extern data_ov004_02209714
        .extern data_ov004_0220971c
        .extern data_ov004_02209724
        .extern data_ov004_02209744
        .extern data_ov004_02209764
        .extern data_ov004_02209766
        .extern data_ov004_022938fc
        .extern data_ov004_022939e4
        .extern func_0208e2f4
        .extern func_ov004_021e3710
        .extern func_ov004_021e7cb4
        .extern func_ov004_021fa0f4
        .extern func_ov004_021fa478
        .extern func_ov004_021fa55c
        .extern func_ov004_021fdf50
        .extern func_ov004_021fdfc4
        .extern func_ov004_021fe2b0
        .extern func_ov004_021fe548
        .extern func_ov004_021feb7c
        .extern func_ov004_021fec2c
        .extern func_ov004_021ff0e0
        .extern func_ov004_021ff308
        .extern func_ov004_021ff474
        .extern func_ov004_021ff71c
        .extern func_ov004_02200900
        .global func_ov004_021fa638
        .arm
func_ov004_021fa638:
    stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, fp, lr}
    sub sp, sp, #0x2c
    ldr r5, _LIT0
    ldr r4, _LIT1
    ldrb sl, [r5]
    ldrb r9, [r5, #0x1]
    ldrb r8, [r5, #0x2]
    ldrb r7, [r5, #0x3]
    ldrb r6, [r5, #0x4]
    ldrb r5, [r5, #0x5]
    mov fp, r0
    str r2, [sp, #0x14]
    mov r2, r3
    str r1, [sp, #0x10]
    ldr r0, [r4]
    ldr r3, [sp, #0x50]
    mov r1, fp
    strb sl, [sp, #0x20]
    strb r9, [sp, #0x21]
    strb r8, [sp, #0x22]
    strb r7, [sp, #0x23]
    strb r6, [sp, #0x24]
    strb r5, [sp, #0x25]
    bl func_ov004_021e7cb4
    str r0, [sp, #0x18]
    mov r0, #0x20
    mov r1, #0x4
    bl func_ov004_021ff71c
    ldr r2, _LIT2
    ldr r1, [sp, #0x10]
    str r0, [r2]
    strb r1, [r0, #0x1c]
    ldr r1, [r2]
    mvn r3, #0x1
    strb r3, [r1, #0x1b]
    ldr r3, [r2]
    ldr r2, [sp, #0x14]
    ldr r0, _LIT3
    strb r2, [r3, #0x1e]
    mov r1, #0x1f
    mov r2, #0x0
    bl func_0208e2f4
    mov r0, #0x0
    ldr r3, _LIT4
    ldr r1, [sp, #0x10]
    mov r2, r0
    ldrb r1, [r3, r1]
    bl func_ov004_021fe548
    ldr r3, _LIT2
    mvn r1, #0x0
    ldr r4, [r3]
    mov r2, #0x100
    str r0, [r4]
    ldr r0, [r3]
    mov r3, #0x0
    ldr r0, [r0]
    bl func_ov004_021fdfc4
    ldr r0, _LIT2
    mvn r1, #0x0
    ldr r0, [r0]
    mov r2, #0x0
    ldr r0, [r0]
    bl func_ov004_021fdf50
    ldr r2, _LIT5
    ldr r0, [sp, #0x10]
    mov sl, #0x0
    ldrb r0, [r2, r0]
    cmp r0, #0x0
    ble .L_1a0
    ldr r0, [sp, #0x10]
    ldr r1, _LIT6
    ldr r4, _LIT2
    add r8, r2, r0
    add r9, r1, r0, lsl #0x1
    str sl, [sp, #0x1c]
    mov r5, sl
    mov fp, sl
    mvn r7, #0x0
    mov r6, #0x100
.L_13c:
    ldr r0, [sp, #0x1c]
    ldrb r1, [r9]
    mov r2, r0
    bl func_ov004_021fe548
    ldr r2, [r4]
    mov r1, r7
    add r2, r2, sl, lsl #0x2
    str r0, [r2, #0x8]
    ldr r0, [r4]
    mov r2, r6
    add r0, r0, sl, lsl #0x2
    ldr r0, [r0, #0x8]
    mov r3, r5
    bl func_ov004_021fdfc4
    ldr r0, [r4]
    mov r1, r7
    add r0, r0, sl, lsl #0x2
    ldr r0, [r0, #0x8]
    mov r2, fp
    bl func_ov004_021fdf50
    ldrb r0, [r8]
    add sl, sl, #0x1
    add r9, r9, #0x1
    cmp sl, r0
    blt .L_13c
.L_1a0:
    add r1, sp, #0x28
    str r1, [sp]
    mov r0, #0x0
    mov r1, #0x20
    mov r2, #0xc
    mov r3, #0x1
    str r0, [sp, #0x4]
    bl func_ov004_021ff0e0
    ldr r1, _LIT2
    ldr r1, [r1]
    str r0, [r1, #0x10]
    mov r0, #0x0
    ldr r1, [sp, #0x28]
    mov r2, r0
    bl func_ov004_021fe2b0
    ldr r1, _LIT2
    ldr r1, [r1]
    str r0, [r1, #0x4]
    bl func_ov004_021e3710
    ldr r1, [sp, #0x10]
    mov r3, #0x2
    mov r5, r1, lsl #0x2
    ldr r1, _LIT7
    ldr r2, _LIT2
    ldrh r4, [r1, r5]
    mov r1, #0x0
    str r4, [sp]
    str r3, [sp, #0x4]
    str r0, [sp, #0x8]
    ldr r0, [sp, #0x18]
    ldr r3, _LIT8
    str r0, [sp, #0xc]
    ldr r0, [r2]
    ldrh r3, [r3, r5]
    ldr r0, [r0, #0x10]
    mov r2, r1
    bl func_ov004_021fec2c
    ldr r0, _LIT2
    mov r2, #0x0
    ldr r3, [r0]
    mov r1, #0x100
    str r2, [sp]
    ldr r0, [r3, #0x10]
    ldr r3, [r3, #0x4]
    bl func_ov004_021feb7c
    mov r0, #0x0
    mov r1, r0
    mov r2, #0x1f
    mov r3, r0
    bl func_ov004_021ff308
    ldr r3, _LIT2
    add r4, sp, #0x20
    ldr r3, [r3]
    mov r0, #0x0
    ldrb r3, [r3, #0x1c]
    mov r1, #0x1
    mov r2, #0x1f
    ldrb r3, [r4, r3]
    bl func_ov004_021ff308
    mov r0, #0x0
    mov r1, #0x3
    mov r2, #0x1f
    mov r3, #0x1
    bl func_ov004_021ff308
    ldr r2, _LIT9
    mov r0, #0x0
    mov r1, #0x1
    bl func_ov004_021ff474
    mov r0, #0xc0
    bl func_ov004_021fa0f4
    mov r2, #0x4000000
    ldr r0, [sp, #0x14]
    ldr r1, [r2]
    cmp r0, #0x0
    bic r0, r1, #0xe000
    orr r0, r0, #0x6000
    str r0, [r2]
    beq .L_300
    ldr r1, _LIT10
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT2
    add sp, sp, #0x2c
    ldr r1, [r1]
    str r0, [r1, #0x14]
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
.L_300:
    ldr r1, _LIT11
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bl func_ov004_02200900
    ldr r1, _LIT2
    ldr r1, [r1]
    str r0, [r1, #0x14]
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, r6, r7, r8, r9, sl, fp, pc}
_LIT0: .word data_ov004_0220971c
_LIT1: .word data_ov004_022938fc
_LIT2: .word data_ov004_022939e4
_LIT3: .word 0x04000050
_LIT4: .word data_ov004_0220970c
_LIT5: .word data_ov004_02209714
_LIT6: .word data_ov004_02209744
_LIT7: .word data_ov004_02209766
_LIT8: .word data_ov004_02209764
_LIT9: .word data_ov004_02209724
_LIT10: .word func_ov004_021fa55c
_LIT11: .word func_ov004_021fa478
