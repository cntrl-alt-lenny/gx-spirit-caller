; func_ov004_021f8b84 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c34
        .extern func_02087f24
        .global func_ov004_021f8b84
        .arm
func_ov004_021f8b84:
    ldr r0, _LIT0
    ldr ip, _LIT1
    ldr r0, [r0]
    mov r1, #0x0
    add r0, r0, #0x90
    bx ip
_LIT0: .word data_ov004_02293c34
_LIT1: .word func_02087f24
