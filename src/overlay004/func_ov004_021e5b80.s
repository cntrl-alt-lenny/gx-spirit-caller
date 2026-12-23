; func_ov004_021e5b80 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b1c
        .global func_ov004_021e5b80
        .arm
func_ov004_021e5b80:
    ldr r1, _LIT0
    ldr r1, [r1]
    strb r0, [r1, #0x124]
    bx lr
_LIT0: .word data_ov004_02293b1c
