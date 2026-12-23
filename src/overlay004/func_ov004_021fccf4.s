; func_ov004_021fccf4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .global func_ov004_021fccf4
        .arm
func_ov004_021fccf4:
    ldr r0, _LIT0
    ldr r0, [r0]
    add r0, r0, #0x100
    ldrh r0, [r0, #0x44]
    bx lr
_LIT0: .word data_ov004_02293c6c
