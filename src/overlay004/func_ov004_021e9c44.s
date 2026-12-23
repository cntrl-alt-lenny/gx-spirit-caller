; func_ov004_021e9c44 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02209440
        .extern data_ov004_02293b6c
        .extern data_ov004_02293b74
        .extern func_ov004_021f7178
        .global func_ov004_021e9c44
        .arm
func_ov004_021e9c44:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb r2, [r1]
    ldr r1, _LIT2
    ldr ip, _LIT3
    ldrb r1, [r1, r2]
    ldr r0, [r0]
    mov r2, r1
    bx ip
_LIT0: .word data_ov004_02293b6c
_LIT1: .word data_ov004_02293b74
_LIT2: .word data_ov004_02209440
_LIT3: .word func_ov004_021f7178
