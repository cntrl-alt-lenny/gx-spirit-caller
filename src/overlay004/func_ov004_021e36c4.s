; func_ov004_021e36c4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293ac8
        .extern func_ov004_021e32b0
        .extern func_ov004_02200acc
        .global func_ov004_021e36c4
        .arm
func_ov004_021e36c4:
    ldr r0, _LIT0
    mov r3, #0x1
    ldr r2, [r0]
    ldr ip, _LIT1
    strb r3, [r2, #0x19]
    ldr r0, [r0]
    ldr r1, _LIT2
    ldr r0, [r0, #0xc]
    bx ip
_LIT0: .word data_ov004_02293ac8
_LIT1: .word func_ov004_02200acc
_LIT2: .word func_ov004_021e32b0
