; func_ov004_021e813c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern func_ov004_021e8100
        .extern func_ov004_02200900
        .global func_ov004_021e813c
        .arm
func_ov004_021e813c:
    ldr ip, _LIT0
    mov r0, #0x0
    ldr r1, _LIT1
    mov r2, r0
    mov r3, #0x78
    bx ip
_LIT0: .word func_ov004_02200900
_LIT1: .word func_ov004_021e8100
