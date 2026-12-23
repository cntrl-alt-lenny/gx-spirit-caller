; func_ov004_021e3620 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ac8
        .global func_ov004_021e3620
        .arm
func_ov004_021e3620:
    ldr r0, _LIT0
    mov r1, #0x1
    ldr r0, [r0]
    strb r1, [r0, #0x18]
    bx lr
_LIT0: .word data_ov004_02293ac8
