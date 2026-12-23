; func_ov004_02200aac - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293cec
        .extern func_ov004_021fe96c
        .global func_ov004_02200aac
        .arm
func_ov004_02200aac:
    ldr r2, _LIT0
    ldr ip, _LIT1
    ldr r2, [r2]
    add r0, r2, r0, lsl #0x6
    ldr r0, [r0, #0x4]
    bx ip
_LIT0: .word data_ov004_02293cec
_LIT1: .word func_ov004_021fe96c
