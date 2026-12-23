; func_ov004_021e76cc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938e0
        .global func_ov004_021e76cc
        .arm
func_ov004_021e76cc:
    cmp r0, #0x0
    ldrne r2, _LIT0
    ldrne r2, [r2, #0x8]
    strne r2, [r0]
    cmp r1, #0x0
    ldrne r0, _LIT0
    ldrne r0, [r0, #0xc]
    strne r0, [r1]
    bx lr
_LIT0: .word data_ov004_022938e0
