; func_ov004_021f865c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d0
        .extern func_ov004_021f7d44
        .global func_ov004_021f865c
        .arm
func_ov004_021f865c:
    ldr r1, _LIT0
    ldr ip, _LIT1
    ldr r1, [r1]
    add r1, r1, #0x4f0
    bx ip
_LIT0: .word data_ov004_022939d0
_LIT1: .word func_ov004_021f7d44
