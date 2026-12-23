; func_ov004_021e3910 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293acc
        .global func_ov004_021e3910
        .arm
func_ov004_021e3910:
    ldr r0, _LIT0
    mov r1, #0x0
    strb r1, [r0]
    bx lr
_LIT0: .word data_ov004_02293acc
