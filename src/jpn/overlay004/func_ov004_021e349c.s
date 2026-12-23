; func_ov004_021e349c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293868
        .global func_ov004_021e349c
        .arm
func_ov004_021e349c:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrsb r0, [r0, #0x16]
    bx lr
_LIT0: .word data_ov004_02293868
