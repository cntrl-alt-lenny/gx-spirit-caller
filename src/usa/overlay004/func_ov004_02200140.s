; func_ov004_02200140 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a50
        .extern func_ov004_021ff6cc
        .extern func_ov004_02200840
        .global func_ov004_02200140
        .arm
func_ov004_02200140:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    ldr r1, [r1, #0x808]
    bl func_ov004_02200840
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293a50
