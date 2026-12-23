; func_ov004_021f5740 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern func_ov004_021ff740
        .global func_ov004_021f5740
        .arm
func_ov004_021f5740:
    ldr ip, _LIT0
    mov r0, r1
    mov r1, #0x20
    bx ip
_LIT0: .word func_ov004_021ff740
