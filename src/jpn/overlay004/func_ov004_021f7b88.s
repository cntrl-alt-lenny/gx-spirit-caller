; func_ov004_021f7b88 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939cc
        .extern func_0209ea54
        .extern func_ov004_021f79f4
        .global func_ov004_021f7b88
        .arm
func_ov004_021f7b88:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r0, _LIT0
    ldr r1, _LIT1
    ldr r2, [r0]
    ldr r0, _LIT2
    add r1, r2, r1
    bl func_0209ea54
    cmp r0, #0x2
    moveq r0, #0x1
    movne r0, #0x0
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_022939cc
_LIT1: .word 0x00001648
_LIT2: .word func_ov004_021f79f4
