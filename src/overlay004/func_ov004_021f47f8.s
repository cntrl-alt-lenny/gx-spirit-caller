; func_ov004_021f47f8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_0220976c
        .extern data_ov004_0220976e
        .extern data_ov004_02209770
        .extern data_ov004_02209772
        .extern data_ov004_02293bf0
        .extern func_ov004_021e3bf8
        .extern func_ov004_021e3ce4
        .global func_ov004_021f47f8
        .arm
func_ov004_021f47f8:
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
    bl func_ov004_021e3bf8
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
    bl func_ov004_021e3ce4
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293bf0
_LIT1: .word data_ov004_0220976c
_LIT2: .word data_ov004_02209770
_LIT3: .word data_ov004_0220976e
_LIT4: .word data_ov004_02209772
