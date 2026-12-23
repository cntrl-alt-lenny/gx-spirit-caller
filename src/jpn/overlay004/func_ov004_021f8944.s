; func_ov004_021f8944 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d4
        .extern func_02087ce4
        .global func_ov004_021f8944
        .arm
func_ov004_021f8944:
    ldr r2, _LIT0
    ldr ip, _LIT1
    ldr r3, [r2]
    mov r2, r1
    mov r1, r0
    add r0, r3, #0x90
    bx ip
_LIT0: .word data_ov004_022939d4
_LIT1: .word func_02087ce4
