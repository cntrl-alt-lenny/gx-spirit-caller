; func_ov004_022005e4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a58
        .extern func_0208cb80
        .extern func_0208cb94
        .extern func_0208cc54
        .extern func_0208cc68
        .extern func_0208cebc
        .extern func_0208cf48
        .extern func_0208cfd4
        .extern func_0208d050
        .extern func_0208d0fc
        .extern func_0208d1d4
        .extern func_0208d314
        .extern func_0208d408
        .extern func_0208d60c
        .extern func_0208d6c4
        .extern func_0208d7d8
        .extern func_0208d944
        .extern func_0209a970
        .extern func_ov004_02200558
        .global func_ov004_022005e4
        .arm
func_ov004_022005e4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_0208cc68
    bl func_0208cc54
    bl func_0208cb94
    bl func_0208cb80
    bl func_ov004_02200558
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_0208d944
    ldr r0, _LIT0
    ldr r0, [r0, #0x4]
    bl func_0208d7d8
    ldr r0, _LIT0
    ldr r0, [r0, #0x8]
    bl func_0208d6c4
    ldr r0, _LIT0
    ldr r0, [r0, #0xc]
    bl func_0208d60c
    ldr r0, _LIT0
    ldr r0, [r0, #0x10]
    bl func_0208d408
    ldr r0, _LIT0
    ldr r0, [r0, #0x14]
    bl func_0208d314
    ldr r0, _LIT0
    ldr r0, [r0, #0x18]
    bl func_0208d1d4
    ldr r0, _LIT0
    ldr r0, [r0, #0x1c]
    bl func_0208d050
    ldr r0, _LIT0
    ldr r0, [r0, #0x20]
    bl func_0208cfd4
    ldr r0, _LIT0
    ldr r0, [r0, #0x24]
    bl func_0208cf48
    ldr r0, _LIT0
    ldr r0, [r0, #0x28]
    bl func_0208cebc
    ldr r0, _LIT0
    ldr r0, [r0, #0x30]
    bl func_0208d0fc
    mov r2, #0x0
    ldr r1, _LIT1
    ldr r0, _LIT2
    strh r2, [r1]
    strh r2, [r0]
    ldr r1, _LIT3
    ldr r0, _LIT4
    str r2, [r1]
    str r2, [r0]
    ldr r1, _LIT5
    ldr r0, _LIT6
    str r2, [r1]
    str r2, [r0]
    ldr r1, _LIT7
    ldr r0, _LIT8
    str r2, [r1]
    str r2, [r0]
    ldr r1, _LIT9
    ldr r0, _LIT10
    str r2, [r1]
    str r2, [r0]
    mov r0, #0x1
    bl func_0209a970
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a58
_LIT1: .word 0x04000050
_LIT2: .word 0x04001050
_LIT3: .word 0x04000010
_LIT4: .word 0x04000014
_LIT5: .word 0x04000018
_LIT6: .word 0x0400001c
_LIT7: .word 0x04001010
_LIT8: .word 0x04001014
_LIT9: .word 0x04001018
_LIT10: .word 0x0400101c
