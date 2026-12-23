; func_ov004_02200720 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a58
        .extern func_0208cb30
        .extern func_0208cb58
        .extern func_0208cb80
        .extern func_0208cb94
        .extern func_0208cba8
        .extern func_0208cbbc
        .extern func_0208cbd0
        .extern func_0208cbe4
        .extern func_0208cbf8
        .extern func_0208cc0c
        .extern func_0208cc30
        .extern func_0208cc54
        .extern func_0208cc68
        .extern func_0208d11c
        .extern func_ov004_02200558
        .global func_ov004_02200720
        .arm
func_ov004_02200720:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_0208cc68
    ldr r1, _LIT0
    str r0, [r1]
    bl func_0208cc54
    ldr r1, _LIT0
    str r0, [r1, #0x4]
    bl func_0208cc30
    ldr r1, _LIT0
    str r0, [r1, #0x8]
    bl func_0208cc0c
    ldr r1, _LIT0
    str r0, [r1, #0xc]
    bl func_0208cbf8
    ldr r1, _LIT0
    str r0, [r1, #0x10]
    bl func_0208cbe4
    ldr r1, _LIT0
    str r0, [r1, #0x14]
    bl func_0208cbd0
    ldr r1, _LIT0
    str r0, [r1, #0x18]
    bl func_0208cb94
    ldr r1, _LIT0
    str r0, [r1, #0x1c]
    bl func_0208cb80
    ldr r1, _LIT0
    str r0, [r1, #0x20]
    bl func_0208cb58
    ldr r1, _LIT0
    str r0, [r1, #0x24]
    bl func_0208cb30
    ldr r1, _LIT0
    str r0, [r1, #0x28]
    bl func_0208cbbc
    ldr r1, _LIT0
    str r0, [r1, #0x2c]
    bl func_0208cba8
    ldr r1, _LIT0
    str r0, [r1, #0x30]
    ldr r0, [r1, #0x2c]
    bl func_0208d11c
    bl func_ov004_02200558
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a58
