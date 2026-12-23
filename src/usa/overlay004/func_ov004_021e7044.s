; func_ov004_021e7044 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938c0
        .global func_ov004_021e7044
        .arm
func_ov004_021e7044:
    ldr r0, _LIT0
    ldr r0, [r0]
    cmp r0, #0x0
    movne r0, #0x1
    moveq r0, #0x0
    bx lr
_LIT0: .word data_ov004_022938c0
