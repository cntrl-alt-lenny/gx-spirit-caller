; func_ov004_021f6ebc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939c0
        .extern func_ov004_021f6e8c
        .extern func_ov004_02200900
        .global func_ov004_021f6ebc
        .arm
func_ov004_021f6ebc:
    ldr r2, _LIT0
    ldr ip, _LIT1
    str r0, [r2]
    ldr r1, _LIT2
    mov r0, #0x1
    mov r2, #0x0
    mov r3, #0x78
    bx ip
_LIT0: .word data_ov004_022939c0
_LIT1: .word func_ov004_02200900
_LIT2: .word func_ov004_021f6e8c
