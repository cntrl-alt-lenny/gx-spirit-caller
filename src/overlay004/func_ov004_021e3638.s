; func_ov004_021e3638 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ac8
        .global func_ov004_021e3638
        .arm
func_ov004_021e3638:
    ldr r0, _LIT0
    mov r1, #0x0
    ldr r0, [r0]
    strb r1, [r0, #0x18]
    bx lr
_LIT0: .word data_ov004_02293ac8
