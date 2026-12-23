; func_ov004_02200204 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_02200224
        .global func_ov004_02200204
        .arm
func_ov004_02200204:
    ldr ip, _LIT0
    ldr r0, [r0, #0x4]
    bx ip
_LIT0: .word func_ov004_02200224
