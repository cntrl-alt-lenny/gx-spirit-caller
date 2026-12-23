; func_ov004_021fd440 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c6c
        .extern func_ov004_021fb790
        .global func_ov004_021fd440
        .arm
func_ov004_021fd440:
    ldr r0, _LIT0
    ldr ip, _LIT1
    ldr r2, [r0]
    add r0, r2, #0x600
    ldrh r1, [r0, #0x48]
    ldr r0, [r2, #0xac8]
    bx ip
_LIT0: .word data_ov004_02293c6c
_LIT1: .word func_ov004_021fb790
