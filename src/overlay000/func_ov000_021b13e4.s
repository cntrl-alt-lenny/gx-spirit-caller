; func_ov000_021b13e4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c40
        .global func_ov000_021b13e4
        .arm
func_ov000_021b13e4:
    ldr r0, _LIT0
    ldr r0, [r0, #0xfa0]
    bx lr
_LIT0: .word data_ov000_021c8c40
