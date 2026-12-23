; func_ov004_021fe65c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a18
        .extern func_ov004_021fdad8
        .global func_ov004_021fe65c
        .arm
func_ov004_021fe65c:
    stmdb sp!, {r4, lr}
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1, r4, lsl #0x2]
    bl func_ov004_021fdad8
    ldr r0, _LIT0
    mov r1, #0x0
    str r1, [r0, r4, lsl #0x2]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a18
