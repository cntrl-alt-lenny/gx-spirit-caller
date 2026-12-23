; func_ov004_021e2ff0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ac4
        .extern func_ov004_021ff92c
        .extern func_ov004_02200310
        .extern func_ov004_02200aa0
        .global func_ov004_021e2ff0
        .arm
func_ov004_021e2ff0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    ldr r1, [r1]
    bl func_ov004_02200aa0
    ldr r0, _LIT0
    ldr r0, [r0]
    ldr r0, [r0, #0x4]
    bl func_ov004_02200310
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293ac4
