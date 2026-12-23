; func_ov004_021de5f8 - byte-exact Thumb disassembly of USA overlay 4.

        .text
        .extern func_ov004_021de63c
        .global func_ov004_021de5f8
        .thumb
func_ov004_021de5f8:
    add r3, r0, #0x0
    str r2, [r3]
    add r0, r1, #0x0
    add r1, r3, #0x4
    ldr r3, _LIT0
    bx r3
_LIT0: .word func_ov004_021de63c
