; func_ov004_021ff0b4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a24
        .extern func_ov004_021fe70c
        .extern func_ov004_0220025c
        .global func_ov004_021ff0b4
        .arm
func_ov004_021ff0b4:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, [r4, #0x30]
    bl func_ov004_0220025c
    ldr r0, _LIT0
    mov r1, r4
    ldr r0, [r0]
    ldr r0, [r0, #0x788]
    bl func_ov004_021fe70c
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov004_02293a24
