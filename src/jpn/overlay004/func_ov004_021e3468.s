; func_ov004_021e3468 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293868
        .global func_ov004_021e3468
        .arm
func_ov004_021e3468:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x16]
    bx lr
_LIT0: .word data_ov004_02293868
