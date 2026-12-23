; func_ov004_021f85cc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022939d0
        .extern func_02094688
        .global func_ov004_021f85cc
        .arm
func_ov004_021f85cc:
    ldr r2, _LIT0
    mov r1, r0
    ldr r0, [r2]
    ldr ip, _LIT1
    mov r2, #0x20
    add r0, r0, #0x440
    bx ip
_LIT0: .word data_ov004_022939d0
_LIT1: .word func_02094688
