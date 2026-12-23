; func_ov004_021ecaf0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293950
        .extern data_ov004_02293954
        .extern func_0208bca0
        .extern func_0208bcf8
        .extern func_ov004_021e39a4
        .extern func_ov004_021ec984
        .extern func_ov004_021ecbcc
        .extern func_ov004_021ece90
        .extern func_ov004_021f7650
        .extern func_ov004_021f7668
        .extern func_ov004_021f7680
        .extern func_ov004_0220084c
        .global func_ov004_021ecaf0
        .arm
func_ov004_021ecaf0:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r4, r0
    bl func_ov004_021f7650
    bl func_ov004_021e39a4
    ldr r0, _LIT0
    ldrh r1, [r0]
    cmp r1, #0x4
    subhi r1, r1, #0x4
    strhih r1, [r0]
    movls r1, #0x0
    strlsh r1, [r0]
    ldr r0, _LIT0
    mov r1, #0x1c
    ldrh r0, [r0]
    bl func_0208bca0
    mov r5, r0
    cmp r5, #0x18
    bne .L_58
    bl func_ov004_021ece90
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_58:
    cmp r5, #0x18
    ble .L_78
    ldr r0, _LIT0
    rsb r1, r5, #0x1c
    ldrh r2, [r0]
    mov r5, #0x0
    add r1, r2, r1
    strh r1, [r0]
.L_78:
    bl func_ov004_021ecbcc
    cmp r5, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    ldr r1, _LIT1
    ldr r0, _LIT0
    ldr r1, [r1]
    ldrh r2, [r0]
    ldrb r0, [r1, #0x53]
    ldrh r1, [r1, #0x40]
    mul r0, r2, r0
    bl func_0208bcf8
    bl func_ov004_021f7680
    bl func_ov004_021f7668
    bl func_ov004_021ec984
    ldr r0, _LIT1
    mov r1, r4
    ldr r2, [r0]
    mov r0, #0x0
    str r0, [r2, #0x38]
    bl func_ov004_0220084c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293950
_LIT1: .word data_ov004_02293954
