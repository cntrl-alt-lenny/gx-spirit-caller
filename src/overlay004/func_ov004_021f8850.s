; func_ov004_021f8850 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .extern func_ov004_021f7fa4
        .global func_ov004_021f8850
        .arm
func_ov004_021f8850:
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldr r2, [r2]
    ldr ip, _LIT2
    add r1, r2, r1
    bx ip
_LIT0: .word data_ov004_02293c30
_LIT1: .word 0x000004cc
_LIT2: .word func_ov004_021f7fa4
