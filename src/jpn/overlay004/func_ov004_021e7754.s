; func_ov004_021e7754 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_0208c8a4
        .extern func_ov004_021f89ac
        .extern func_ov004_021fdcdc
        .extern func_ov004_021fe424
        .extern func_ov004_021feae8
        .extern func_ov004_021ff1bc
        .extern func_ov004_021ff78c
        .extern func_ov004_021ffdfc
        .extern func_ov004_021ffedc
        .extern func_ov004_02200140
        .extern func_ov004_0220050c
        .extern func_ov004_022005e4
        .extern func_ov004_022009e4
        .global func_ov004_021e7754
        .arm
func_ov004_021e7754:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_0208c8a4
    ldr r1, _LIT0
    ldr r0, [r1]
    bic r0, r0, #0x10000
    str r0, [r1]
    bl func_ov004_0220050c
    bl func_ov004_021ffdfc
    bl func_ov004_021ffedc
    bl func_ov004_021f89ac
    bl func_ov004_021fe424
    bl func_ov004_02200140
    bl func_ov004_021ff1bc
    bl func_ov004_021feae8
    bl func_ov004_021fdcdc
    bl func_ov004_022009e4
    bl func_ov004_021ff78c
    bl func_ov004_022005e4
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04001000
