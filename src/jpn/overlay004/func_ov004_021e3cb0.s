; func_ov004_021e3cb0 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938b4
        .extern func_ov004_021ff6cc
        .global func_ov004_021e3cb0
        .arm
func_ov004_021e3cb0:
    ldr ip, _LIT0
    ldr r0, _LIT1
    bx ip
_LIT0: .word func_ov004_021ff6cc
_LIT1: .word data_ov004_022938b4
