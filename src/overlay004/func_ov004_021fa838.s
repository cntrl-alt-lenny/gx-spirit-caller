; func_ov004_021fa838 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c44
        .global func_ov004_021fa838
        .arm
func_ov004_021fa838:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrsb r0, [r0, #0x1b]
    bx lr
_LIT0: .word data_ov004_02293c44
