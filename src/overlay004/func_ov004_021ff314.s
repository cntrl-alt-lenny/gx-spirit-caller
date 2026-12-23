; func_ov004_021ff314 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c84
        .extern func_ov004_021fe96c
        .extern func_ov004_022004bc
        .global func_ov004_021ff314
        .arm
func_ov004_021ff314:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, [r4, #0x30]
    bl func_ov004_022004bc
    ldr r0, _LIT0
    mov r1, r4
    ldr r0, [r0]
    ldr r0, [r0, #0x788]
    bl func_ov004_021fe96c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293c84
