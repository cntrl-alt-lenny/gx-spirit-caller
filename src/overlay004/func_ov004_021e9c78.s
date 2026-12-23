; func_ov004_021e9c78 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209490
        .extern data_ov004_02209492
        .extern data_ov004_02209494
        .extern data_ov004_02209496
        .extern data_ov004_02293b6c
        .extern func_0208bd88
        .extern func_ov004_021e3bf8
        .extern func_ov004_021f8be8
        .global func_ov004_021e9c78
        .arm
func_ov004_021e9c78:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    cmp r0, #0x1
    bne .L_30
    ldr r0, _LIT0
    mov r1, #0x3
    ldrb r0, [r0]
    add r0, r0, #0x2
    bl func_0208bd88
    ldr r1, _LIT0
    strb r0, [r1]
    b .L_4c
.L_30:
    ldr r0, _LIT0
    mov r1, #0x3
    ldrb r0, [r0]
    add r0, r0, #0x1
    bl func_0208bd88
    ldr r1, _LIT0
    strb r0, [r1]
.L_4c:
    mov r0, #0x8
    bl func_ov004_021f8be8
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
    bl func_ov004_021e3bf8
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293b6c
_LIT1: .word data_ov004_02209490
_LIT2: .word data_ov004_02209494
_LIT3: .word data_ov004_02209492
_LIT4: .word data_ov004_02209496
