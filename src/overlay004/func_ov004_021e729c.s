; func_ov004_021e729c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b20
        .global func_ov004_021e729c
        .arm
func_ov004_021e729c:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x66]
    bx lr
_LIT0: .word data_ov004_02293b20
