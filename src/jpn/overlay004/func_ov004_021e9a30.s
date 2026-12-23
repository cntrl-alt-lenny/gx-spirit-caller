; func_ov004_021e9a30 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_022091e0
        .extern data_ov004_0229390c
        .extern data_ov004_02293914
        .extern func_ov004_021f6f18
        .global func_ov004_021e9a30
        .arm
func_ov004_021e9a30:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb r2, [r1]
    ldr r1, _LIT2
    ldr ip, _LIT3
    ldrb r1, [r1, r2]
    ldr r0, [r0]
    mov r2, r1
    bx ip
_LIT0: .word data_ov004_0229390c
_LIT1: .word data_ov004_02293914
_LIT2: .word data_ov004_022091e0
_LIT3: .word func_ov004_021f6f18
