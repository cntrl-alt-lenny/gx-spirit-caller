; func_ov004_02200844 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cb8
        .extern func_0208cc68
        .extern func_0208cc7c
        .extern func_0208cd3c
        .extern func_0208cd50
        .extern func_0208cfa4
        .extern func_0208d030
        .extern func_0208d0bc
        .extern func_0208d138
        .extern func_0208d1e4
        .extern func_0208d2bc
        .extern func_0208d3fc
        .extern func_0208d4f0
        .extern func_0208d6f4
        .extern func_0208d7ac
        .extern func_0208d8c0
        .extern func_0208da2c
        .extern func_0209aa64
        .extern func_ov004_022007b8
        .global func_ov004_02200844
        .arm
func_ov004_02200844:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_0208cd50
    bl func_0208cd3c
    bl func_0208cc7c
    bl func_0208cc68
    bl func_ov004_022007b8
    ldr r0, _LIT0
    ldr r0, [r0]
    bl func_0208da2c
    ldr r0, _LIT0
    ldr r0, [r0, #0x4]
    bl func_0208d8c0
    ldr r0, _LIT0
    ldr r0, [r0, #0x8]
    bl func_0208d7ac
    ldr r0, _LIT0
    ldr r0, [r0, #0xc]
    bl func_0208d6f4
    ldr r0, _LIT0
    ldr r0, [r0, #0x10]
    bl func_0208d4f0
    ldr r0, _LIT0
    ldr r0, [r0, #0x14]
    bl func_0208d3fc
    ldr r0, _LIT0
    ldr r0, [r0, #0x18]
    bl func_0208d2bc
    ldr r0, _LIT0
    ldr r0, [r0, #0x1c]
    bl func_0208d138
    ldr r0, _LIT0
    ldr r0, [r0, #0x20]
    bl func_0208d0bc
    ldr r0, _LIT0
    ldr r0, [r0, #0x24]
    bl func_0208d030
    ldr r0, _LIT0
    ldr r0, [r0, #0x28]
    bl func_0208cfa4
    ldr r0, _LIT0
    ldr r0, [r0, #0x30]
    bl func_0208d1e4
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
    bl func_0209aa64
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293cb8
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
