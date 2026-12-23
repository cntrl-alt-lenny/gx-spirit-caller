; func_ov004_02200980 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cb8
        .extern func_0208cc18
        .extern func_0208cc40
        .extern func_0208cc68
        .extern func_0208cc7c
        .extern func_0208cc90
        .extern func_0208cca4
        .extern func_0208ccb8
        .extern func_0208cccc
        .extern func_0208cce0
        .extern func_0208ccf4
        .extern func_0208cd18
        .extern func_0208cd3c
        .extern func_0208cd50
        .extern func_0208d204
        .extern func_ov004_022007b8
        .global func_ov004_02200980
        .arm
func_ov004_02200980:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_0208cd50
    ldr r1, _LIT0
    str r0, [r1]
    bl func_0208cd3c
    ldr r1, _LIT0
    str r0, [r1, #0x4]
    bl func_0208cd18
    ldr r1, _LIT0
    str r0, [r1, #0x8]
    bl func_0208ccf4
    ldr r1, _LIT0
    str r0, [r1, #0xc]
    bl func_0208cce0
    ldr r1, _LIT0
    str r0, [r1, #0x10]
    bl func_0208cccc
    ldr r1, _LIT0
    str r0, [r1, #0x14]
    bl func_0208ccb8
    ldr r1, _LIT0
    str r0, [r1, #0x18]
    bl func_0208cc7c
    ldr r1, _LIT0
    str r0, [r1, #0x1c]
    bl func_0208cc68
    ldr r1, _LIT0
    str r0, [r1, #0x20]
    bl func_0208cc40
    ldr r1, _LIT0
    str r0, [r1, #0x24]
    bl func_0208cc18
    ldr r1, _LIT0
    str r0, [r1, #0x28]
    bl func_0208cca4
    ldr r1, _LIT0
    str r0, [r1, #0x2c]
    bl func_0208cc90
    ldr r1, _LIT0
    str r0, [r1, #0x30]
    ldr r0, [r1, #0x2c]
    bl func_0208d204
    bl func_ov004_022007b8
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293cb8
