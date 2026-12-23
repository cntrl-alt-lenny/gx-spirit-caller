; func_ov004_021feff8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293c84
        .extern func_ov004_021ff024
        .global func_ov004_021feff8
        .arm
func_ov004_021feff8:
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldr r3, [r2]
    mov r2, #0x38
    add r1, r3, r1
    mla r0, r2, r0, r1
    ldr ip, _LIT2
    bx ip
_LIT0: .word data_ov004_02293c84
_LIT1: .word 0x00000718
_LIT2: .word func_ov004_021ff024
