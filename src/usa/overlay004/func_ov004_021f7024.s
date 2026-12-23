; func_ov004_021f7024 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939bc
        .extern func_ov004_021ff6cc
        .extern func_ov004_02200840
        .global func_ov004_021f7024
        .arm
func_ov004_021f7024:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    ldr r1, [r1]
    bl func_ov004_02200840
    ldr r0, _LIT0
    bl func_ov004_021ff6cc
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939bc
