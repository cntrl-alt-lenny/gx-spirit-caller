; func_ov004_021e5994 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938bc
        .global func_ov004_021e5994
        .arm
func_ov004_021e5994:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x11c]
    bx lr
_LIT0: .word data_ov004_022938bc
