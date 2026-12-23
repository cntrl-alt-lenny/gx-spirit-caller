; func_ov004_021f8be8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c34
        .extern func_0208a4ec
        .global func_ov004_021f8be8
        .arm
func_ov004_021f8be8:
    ldr r1, _LIT0
    mov r2, r0
    ldr r0, [r1]
    ldr ip, _LIT1
    mov r1, #0x0
    add r0, r0, #0x90
    bx ip
_LIT0: .word data_ov004_02293c34
_LIT1: .word func_0208a4ec
