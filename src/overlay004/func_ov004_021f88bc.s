; func_ov004_021f88bc - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c30
        .extern func_ov004_021f7fa4
        .global func_ov004_021f88bc
        .arm
func_ov004_021f88bc:
    ldr r1, _LIT0
    ldr ip, _LIT1
    ldr r1, [r1]
    add r1, r1, #0x4f0
    bx ip
_LIT0: .word data_ov004_02293c30
_LIT1: .word func_ov004_021f7fa4
