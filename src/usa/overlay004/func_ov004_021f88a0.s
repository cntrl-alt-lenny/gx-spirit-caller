; func_ov004_021f88a0 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022939d0
        .global func_ov004_021f88a0
        .arm
func_ov004_021f88a0:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x400
    bx lr
_LIT0: .word data_ov004_022939d0
