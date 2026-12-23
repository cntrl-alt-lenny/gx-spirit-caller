; func_ov004_021f8bc8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c34
        .extern func_02087ea0
        .global func_ov004_021f8bc8
        .arm
func_ov004_021f8bc8:
    ldr r2, _LIT0
    mov r1, r0
    ldr r0, [r2]
    ldr ip, _LIT1
    add r0, r0, #0x90
    bx ip
_LIT0: .word data_ov004_02293c34
_LIT1: .word func_02087ea0
