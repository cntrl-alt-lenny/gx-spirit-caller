; func_ov000_021b282c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .global func_ov000_021b282c
        .arm
func_ov000_021b282c:
    ldr r1, _LIT0
    and r0, r0, #0xf
    ldr r2, [r1, #0xf84]
    bic r2, r2, #0xf
    orr r0, r2, r0
    str r0, [r1, #0xf84]
    bx lr
_LIT0: .word data_ov000_021c8c8c
