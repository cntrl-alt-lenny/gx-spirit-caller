; func_ov004_021fdad8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a10
        .extern func_ov004_021fe70c
        .extern func_ov004_021ff6cc
        .global func_ov004_021fdad8
        .arm
func_ov004_021fdad8:
    stmdb sp!, {r0, r1, r2, r3}
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    add r0, sp, #0x8
    bl func_ov004_021ff6cc
    ldr r0, _LIT0
    ldr r1, [sp, #0x8]
    ldr r0, [r0]
    ldr r0, [r0, #0x84]
    bl func_ov004_021fe70c
    add sp, sp, #0x4
    ldmia sp!, {lr}
    add sp, sp, #0x10
    bx lr
_LIT0: .word data_ov004_02293a10
