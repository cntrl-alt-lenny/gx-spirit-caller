; func_ov004_021e8350 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021e8314
        .extern func_ov004_02200b60
        .global func_ov004_021e8350
        .arm
func_ov004_021e8350:
    ldr ip, _LIT0
    mov r0, #0x0
    ldr r1, _LIT1
    mov r2, r0
    mov r3, #0x78
    bx ip
_LIT0: .word func_ov004_02200b60
_LIT1: .word func_ov004_021e8314
