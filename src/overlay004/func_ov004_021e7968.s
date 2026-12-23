; func_ov004_021e7968 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_0208c98c
        .extern func_ov004_021f8c0c
        .extern func_ov004_021fdf3c
        .extern func_ov004_021fe684
        .extern func_ov004_021fed48
        .extern func_ov004_021ff41c
        .extern func_ov004_021ff9ec
        .extern func_ov004_0220005c
        .extern func_ov004_0220013c
        .extern func_ov004_022003a0
        .extern func_ov004_0220076c
        .extern func_ov004_02200844
        .extern func_ov004_02200c44
        .global func_ov004_021e7968
        .arm
func_ov004_021e7968:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    bl func_0208c98c
    ldr r1, _LIT0
    ldr r0, [r1]
    bic r0, r0, #0x10000
    str r0, [r1]
    bl func_ov004_0220076c
    bl func_ov004_0220005c
    bl func_ov004_0220013c
    bl func_ov004_021f8c0c
    bl func_ov004_021fe684
    bl func_ov004_022003a0
    bl func_ov004_021ff41c
    bl func_ov004_021fed48
    bl func_ov004_021fdf3c
    bl func_ov004_02200c44
    bl func_ov004_021ff9ec
    bl func_ov004_02200844
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word 0x04001000
