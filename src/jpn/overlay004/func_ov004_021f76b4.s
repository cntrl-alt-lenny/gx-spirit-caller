; func_ov004_021f76b4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939c8
        .extern func_ov004_021fe224
        .extern func_ov004_021ff6cc
        .extern func_ov004_02200840
        .global func_ov004_021f76b4
        .arm
func_ov004_021f76b4:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x0
    ldr r1, [r1]
    ldr r1, [r1, #0xc]
    bl func_ov004_02200840
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0]
    bl func_ov004_021fe224
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939c8
