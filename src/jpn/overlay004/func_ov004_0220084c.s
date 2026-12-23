; func_ov004_0220084c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a8c
        .extern func_ov004_021fe70c
        .global func_ov004_0220084c
        .arm
func_ov004_0220084c:
    ldr r2, _LIT0
    ldr ip, _LIT1
    ldr r2, [r2]
    add r0, r2, r0, lsl #0x6
    ldr r0, [r0, #0x4]
    bx ip
_LIT0: .word data_ov004_02293a8c
_LIT1: .word func_ov004_021fe70c
