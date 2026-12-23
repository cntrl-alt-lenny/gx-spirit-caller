; func_ov004_021e7d10 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938f0
        .extern func_ov004_021fdad8
        .extern func_ov004_021fe70c
        .global func_ov004_021e7d10
        .arm
func_ov004_021e7d10:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, [r4, #0x8]
    bl func_ov004_021fdad8
    ldr r0, _LIT0
    mov r1, r4
    ldr r0, [r0]
    ldr r0, [r0, #0x60]
    bl func_ov004_021fe70c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_022938f0
