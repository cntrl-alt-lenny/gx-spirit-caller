; func_ov004_021f8924 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d4
        .extern func_02087e3c
        .global func_ov004_021f8924
        .arm
func_ov004_021f8924:
    ldr r0, _LIT0
    ldr ip, _LIT1
    ldr r0, [r0]
    mov r1, #0x0
    add r0, r0, #0x90
    bx ip
_LIT0: .word data_ov004_022939d4
_LIT1: .word func_02087e3c
