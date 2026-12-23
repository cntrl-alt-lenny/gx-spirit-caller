; func_ov004_021e7670 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022938d0
        .global func_ov004_021e7670
        .arm
func_ov004_021e7670:
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
    bx lr
_LIT0: .word data_ov004_022938d0
