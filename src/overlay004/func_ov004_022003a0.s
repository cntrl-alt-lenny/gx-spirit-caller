; func_ov004_022003a0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cb0
        .extern func_ov004_021ff92c
        .extern func_ov004_02200aa0
        .global func_ov004_022003a0
        .arm
func_ov004_022003a0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r0, #0x1
    ldr r1, [r1]
    ldr r1, [r1, #0x808]
    bl func_ov004_02200aa0
    ldr r0, _LIT0
    bl func_ov004_021ff92c
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293cb0
