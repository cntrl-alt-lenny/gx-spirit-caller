; func_ov004_021f8988 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d4
        .extern func_0208a404
        .global func_ov004_021f8988
        .arm
func_ov004_021f8988:
    ldr r1, _LIT0
    mov r2, r0
    ldr r0, [r1]
    ldr ip, _LIT1
    mov r1, #0x0
    add r0, r0, #0x90
    bx ip
_LIT0: .word data_ov004_022939d4
_LIT1: .word func_0208a404
