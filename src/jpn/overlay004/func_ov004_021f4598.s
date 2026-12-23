; func_ov004_021f4598 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_0220950c
        .extern data_ov004_0220950e
        .extern data_ov004_02209510
        .extern data_ov004_02209512
        .extern data_ov004_02293990
        .extern func_ov004_021e39e4
        .extern func_ov004_021e3ad0
        .global func_ov004_021f4598
        .arm
func_ov004_021f4598:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldrb r2, [r0]
    cmp r2, #0x4
    bcs .L_48
    mov ip, r2, lsl #0x3
    ldr r0, _LIT1
    ldr r1, _LIT2
    ldr r2, _LIT3
    ldr r3, _LIT4
    ldrh r0, [r0, ip]
    ldrh r1, [r1, ip]
    ldrh r2, [r2, ip]
    ldrh r3, [r3, ip]
    bl func_ov004_021e39e4
    add sp, sp, #0x4
    ldmia sp!, {pc}
.L_48:
    ldr r1, _LIT1
    mov r3, r2, lsl #0x3
    ldr r2, _LIT2
    ldr r0, _LIT3
    ldrh r1, [r1, r3]
    ldrh r2, [r2, r3]
    ldrh r3, [r0, r3]
    mov r0, #0x0
    bl func_ov004_021e3ad0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293990
_LIT1: .word data_ov004_0220950c
_LIT2: .word data_ov004_02209510
_LIT3: .word data_ov004_0220950e
_LIT4: .word data_ov004_02209512
