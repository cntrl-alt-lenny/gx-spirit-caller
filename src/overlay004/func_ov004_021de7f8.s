; func_ov004_021de7f8 - byte-exact Thumb disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022923f0
        .extern func_0209256c
        .global func_ov004_021de7f8
        .thumb
func_ov004_021de7f8:
    add r1, r0, #0x0
    ldr r0, _LIT0
    mov r2, #0x0
    ldr r3, _LIT1
    bx r3
    .short 0x46c0
_LIT0: .word data_ov004_022923f0
_LIT1: .word func_0209256c
