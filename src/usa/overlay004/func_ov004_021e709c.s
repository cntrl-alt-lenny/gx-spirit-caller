; func_ov004_021e709c - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938c0
        .global func_ov004_021e709c
        .arm
func_ov004_021e709c:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x60]
    bx lr
_LIT0: .word data_ov004_022938c0
