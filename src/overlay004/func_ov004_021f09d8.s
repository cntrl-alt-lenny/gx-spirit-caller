; func_ov004_021f09d8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bd0
        .extern data_ov004_02293bd4
        .extern func_0208bd88
        .extern func_ov004_021e3bb8
        .extern func_ov004_021f0790
        .extern func_ov004_021f0e64
        .extern func_ov004_021f1728
        .extern func_ov004_021f78b0
        .extern func_ov004_021f78c8
        .extern func_ov004_021f78e0
        .extern func_ov004_02200aac
        .global func_ov004_021f09d8
        .arm
func_ov004_021f09d8:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021f78b0
    bl func_ov004_021e3bb8
    ldr r0, _LIT0
    mov r1, #0x1d
    ldrh r2, [r0]
    add r2, r2, #0x6
    strh r2, [r0]
    ldrh r0, [r0]
    bl func_0208bd88
    cmp r0, #0x6
    blt .L_3c
    bl func_ov004_021f0e64
    ldmia sp!, {r4, pc}
.L_3c:
    ldr r1, _LIT0
    ldrh r2, [r1]
    sub r0, r2, r0
    strh r0, [r1]
    bl func_ov004_021f1728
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
    bl func_ov004_021f78e0
    bl func_ov004_021f78c8
    bl func_ov004_021f0790
    ldr r0, _LIT2
    mov r1, r4
    ldr r2, [r0]
    mov r0, #0x0
    str r0, [r2, #0x38]
    bl func_ov004_02200aac
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bd0
_LIT1: .word 0xe1fc780f
_LIT2: .word data_ov004_02293bd4
