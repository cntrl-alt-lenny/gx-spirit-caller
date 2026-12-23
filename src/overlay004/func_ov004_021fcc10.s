; func_ov004_021fcc10 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c68
        .global func_ov004_021fcc10
        .arm
func_ov004_021fcc10:
    ldr r1, _LIT0
    ldr r2, [r1]
    ldr r1, [r2, #0x40]
    sub r1, r1, #0x9
    cmp r1, #0x1
    strhi r0, [r2, #0x54]
    bx lr
_LIT0: .word data_ov004_02293c68
