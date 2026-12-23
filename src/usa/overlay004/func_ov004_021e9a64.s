; func_ov004_021e9a64 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209230
        .extern data_ov004_02209232
        .extern data_ov004_02209234
        .extern data_ov004_02209236
        .extern data_ov004_0229390c
        .extern func_0208bca0
        .extern func_ov004_021e39e4
        .extern func_ov004_021f8988
        .global func_ov004_021e9a64
        .arm
func_ov004_021e9a64:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r0, #0x1
    bne .L_30
    ldr r0, _LIT0
    mov r1, #0x3
    ldrb r0, [r0]
    add r0, r0, #0x2
    bl func_0208bca0
    ldr r1, _LIT0
    strb r0, [r1]
    b .L_4c
.L_30:
    ldr r0, _LIT0
    mov r1, #0x3
    ldrb r0, [r0]
    add r0, r0, #0x1
    bl func_0208bca0
    ldr r1, _LIT0
    strb r0, [r1]
.L_4c:
    mov r0, #0x8
    bl func_ov004_021f8988
    ldr r0, _LIT0
    ldr ip, _LIT1
    ldrb r0, [r0]
    ldr r1, _LIT2
    ldr r2, _LIT3
    mov lr, r0, lsl #0x3
    ldr r3, _LIT4
    ldrh r0, [ip, lr]
    ldrh r1, [r1, lr]
    ldrh r2, [r2, lr]
    ldrh r3, [r3, lr]
    bl func_ov004_021e39e4
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229390c
_LIT1: .word data_ov004_02209230
_LIT2: .word data_ov004_02209234
_LIT3: .word data_ov004_02209232
_LIT4: .word data_ov004_02209236
