; func_ov004_021de80c - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern func_ov004_021de850
        .global func_ov004_021de80c
        .thumb
func_ov004_021de80c:
    add r3, r0, #0x0
    str r2, [r3]
    add r0, r1, #0x0
    add r1, r3, #0x4
    ldr r3, _LIT0
    bx r3
_LIT0: .word func_ov004_021de850
