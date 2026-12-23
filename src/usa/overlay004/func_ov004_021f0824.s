; func_ov004_021f0824 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293970
        .extern data_ov004_02293974
        .extern func_0208bca0
        .extern func_ov004_021e39a4
        .extern func_ov004_021f0530
        .extern func_ov004_021f0c04
        .extern func_ov004_021f14c8
        .extern func_ov004_021f7650
        .extern func_ov004_021f7668
        .extern func_ov004_021f7680
        .extern func_ov004_0220084c
        .global func_ov004_021f0824
        .arm
func_ov004_021f0824:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r4, r0
    bl func_ov004_021f7650
    bl func_ov004_021e39a4
    ldr r0, _LIT0
    ldrh r1, [r0]
    cmp r1, #0x6
    subhi r1, r1, #0x6
    strhih r1, [r0]
    movls r1, #0x0
    strlsh r1, [r0]
    ldr r0, _LIT0
    mov r1, #0x1d
    ldrh r0, [r0]
    bl func_0208bca0
    mov r5, r0
    cmp r5, #0x17
    bne .L_58
    bl func_ov004_021f14c8
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
.L_58:
    cmp r5, #0x17
    ble .L_78
    ldr r0, _LIT0
    rsb r1, r5, #0x1d
    ldrh r2, [r0]
    mov r5, #0x0
    add r1, r2, r1
    strh r1, [r0]
.L_78:
    bl func_ov004_021f0c04
    cmp r5, #0x0
    addne sp, sp, #0x4
    ldmneia sp!, {r4, r5, pc}
    ldr r1, _LIT0
    mov r0, #0x37
    ldrh r1, [r1]
    ldr r2, _LIT1
    mul r3, r1, r0
    smull r1, r0, r2, r3
    add r0, r3, r0
    mov r0, r0, asr #0x7
    mov r1, r3, lsr #0x1f
    add r0, r1, r0
    bl func_ov004_021f7680
    bl func_ov004_021f7668
    bl func_ov004_021f0530
    ldr r0, _LIT2
    mov r1, r4
    ldr r2, [r0]
    mov r0, #0x0
    str r0, [r2, #0x38]
    bl func_ov004_0220084c
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293970
_LIT1: .word 0xe1fc780f
_LIT2: .word data_ov004_02293974
