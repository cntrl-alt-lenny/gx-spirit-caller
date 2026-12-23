; func_ov004_021e72b0 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b20
        .global func_ov004_021e72b0
        .arm
func_ov004_021e72b0:
    ldr r0, _LIT0
    ldr r0, [r0]
    ldrb r0, [r0, #0x60]
    bx lr
_LIT0: .word data_ov004_02293b20
