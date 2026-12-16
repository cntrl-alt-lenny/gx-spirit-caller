; func_ov000_021b1de8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_02105884
        .global func_ov000_021b1de8
        .arm
func_ov000_021b1de8:
    ldr r1, [r0]
    ldr r0, _LIT0
    ldr r0, [r0, r1, lsl #0x2]
    bx lr
_LIT0: .word data_02105884
