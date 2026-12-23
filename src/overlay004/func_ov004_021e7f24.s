; func_ov004_021e7f24 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b50
        .extern func_ov004_021fdd38
        .extern func_ov004_021fe96c
        .global func_ov004_021e7f24
        .arm
func_ov004_021e7f24:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, [r4, #0x8]
    bl func_ov004_021fdd38
    ldr r0, _LIT0
    mov r1, r4
    ldr r0, [r0]
    ldr r0, [r0, #0x60]
    bl func_ov004_021fe96c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293b50
