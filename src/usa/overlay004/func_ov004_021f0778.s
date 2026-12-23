; func_ov004_021f0778 - byte-exact ARM disassembly of USA overlay 4.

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
        .global func_ov004_021f0778
        .arm
func_ov004_021f0778:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021f7650
    bl func_ov004_021e39a4
    ldr r0, _LIT0
    mov r1, #0x1d
    ldrh r2, [r0]
    add r2, r2, #0x6
    strh r2, [r0]
    ldrh r0, [r0]
    bl func_0208bca0
    cmp r0, #0x6
    blt .L_3c
    bl func_ov004_021f0c04
    ldmia sp!, {r4, pc}
.L_3c:
    ldr r1, _LIT0
    ldrh r2, [r1]
    sub r0, r2, r0
    strh r0, [r1]
    bl func_ov004_021f14c8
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
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293970
_LIT1: .word 0xe1fc780f
_LIT2: .word data_ov004_02293974
