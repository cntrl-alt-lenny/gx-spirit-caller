; func_ov004_021ec984 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022092b8
        .extern data_ov004_022092ba
        .extern data_ov004_022092bc
        .extern data_ov004_0229394c
        .extern func_ov004_021e3ad0
        .global func_ov004_021ec984
        .arm
func_ov004_021ec984:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldrb r2, [r0]
    ldr r3, _LIT2
    mov ip, r2, lsl #0x3
    cmp r2, #0x4
    ldr r2, _LIT3
    movcc r0, #0x2
    ldrh r1, [r1, ip]
    ldrh r2, [r2, ip]
    ldrh r3, [r3, ip]
    movcs r0, #0x3
    bl func_ov004_021e3ad0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_0229394c
_LIT1: .word data_ov004_022092b8
_LIT2: .word data_ov004_022092ba
_LIT3: .word data_ov004_022092bc
