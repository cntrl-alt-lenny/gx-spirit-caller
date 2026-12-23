; func_ov004_021e596c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938bc
        .global func_ov004_021e596c
        .arm
func_ov004_021e596c:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x124]
    bx lr
_LIT0: .word data_ov004_022938bc
