; func_ov004_02200214 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_02200224
        .global func_ov004_02200214
        .arm
func_ov004_02200214:
    ldr ip, _LIT0
    add r0, r0, #0x8
    bx ip
_LIT0: .word func_ov004_02200224
