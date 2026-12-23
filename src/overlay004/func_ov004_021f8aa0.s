; func_ov004_021f8aa0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .extern func_02094688
        .global func_ov004_021f8aa0
        .arm
func_ov004_021f8aa0:
    stmdb sp!, {lr}
    sub sp, sp, #0x4
    ldr r1, _LIT0
    mov r2, #0x20
    ldr r1, [r1]
    add r1, r1, #0x440
    bl func_02094688
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x4e7]
    add sp, sp, #0x4
    ldmia sp!, {pc}
_LIT0: .word data_ov004_02293c30
