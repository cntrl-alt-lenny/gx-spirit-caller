; func_ov004_021e7708 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938e0
        .global func_ov004_021e7708
        .arm
func_ov004_021e7708:
    cmp r0, #0x0
    ldrne r2, _LIT0
    ldrne r2, [r2]
    strne r2, [r0]
    cmp r1, #0x0
    ldrne r0, _LIT0
    ldrne r0, [r0, #0x4]
    strne r0, [r1]
    bx lr
_LIT0: .word data_ov004_022938e0
