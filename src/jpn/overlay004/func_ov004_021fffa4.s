; func_ov004_021fffa4 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021fffc4
        .global func_ov004_021fffa4
        .arm
func_ov004_021fffa4:
    ldr ip, _LIT0
    ldr r0, [r0, #0x4]
    bx ip
_LIT0: .word func_ov004_021fffc4
