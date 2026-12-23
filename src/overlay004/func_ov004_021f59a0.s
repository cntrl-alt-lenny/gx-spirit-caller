; func_ov004_021f59a0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021ff9a0
        .global func_ov004_021f59a0
        .arm
func_ov004_021f59a0:
    ldr ip, _LIT0
    mov r0, r1
    mov r1, #0x20
    bx ip
_LIT0: .word func_ov004_021ff9a0
