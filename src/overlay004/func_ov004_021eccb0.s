; func_ov004_021eccb0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bb0
        .extern data_ov004_02293bb4
        .extern func_0208bd88
        .extern func_0208bde0
        .extern func_ov004_021e3bb8
        .extern func_ov004_021ecbe4
        .extern func_ov004_021ece2c
        .extern func_ov004_021ed0f0
        .extern func_ov004_021f78b0
        .extern func_ov004_021f78c8
        .extern func_ov004_021f78e0
        .extern func_ov004_02200aac
        .global func_ov004_021eccb0
        .arm
func_ov004_021eccb0:
    stmdb sp!, {r4, lr}
    mov r4, r0
    bl func_ov004_021f78b0
    bl func_ov004_021e3bb8
    ldr r0, _LIT0
    mov r1, #0x1c
    ldrh r2, [r0]
    add r2, r2, #0x4
    strh r2, [r0]
    ldrh r0, [r0]
    bl func_0208bd88
    cmp r0, #0x4
    blt .L_3c
    bl func_ov004_021ece2c
    ldmia sp!, {r4, pc}
.L_3c:
    ldr r1, _LIT0
    ldrh r2, [r1]
    sub r0, r2, r0
    strh r0, [r1]
    bl func_ov004_021ed0f0
    ldr r1, _LIT1
    ldr r0, _LIT0
    ldr r1, [r1]
    ldrh r2, [r0]
    ldrb r0, [r1, #0x53]
    ldrh r1, [r1, #0x40]
    mul r0, r2, r0
    bl func_0208bde0
    bl func_ov004_021f78e0
    bl func_ov004_021f78c8
    bl func_ov004_021ecbe4
    ldr r0, _LIT1
    mov r1, r4
    ldr r2, [r0]
    mov r0, #0x0
    str r0, [r2, #0x38]
    bl func_ov004_02200aac
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293bb0
_LIT1: .word data_ov004_02293bb4
