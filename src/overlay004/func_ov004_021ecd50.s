; func_ov004_021ecd50 - byte-exact ARM disassembly of EUR overlay 4.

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
        .global func_ov004_021ecd50
        .arm
func_ov004_021ecd50:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x4
    mov r4, r0
    bl func_ov004_021f78b0
    bl func_ov004_021e3bb8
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
    bl func_0208bd88
    mov r5, r0
    cmp r5, #0x18
    bne .L_58
    bl func_ov004_021ed0f0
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
    bl func_ov004_021ece2c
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
    add sp, sp, #0x4
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293bb0
_LIT1: .word data_ov004_02293bb4
