; func_ov004_021f03d4 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_022095e0
        .extern data_ov004_02293bc4
        .extern data_ov004_02293bd4
        .extern func_ov004_021f7178
        .global func_ov004_021f03d4
        .arm
func_ov004_021f03d4:
    ldr r1, _LIT0
    ldr r0, _LIT1
    ldrb r2, [r1]
    ldr r0, [r0]
    ldr r1, _LIT2
    sub r2, r2, #0xb
    ldrb r1, [r1, r2]
    ldr ip, _LIT3
    ldr r0, [r0, #0x10]
    mov r2, r1
    bx ip
_LIT0: .word data_ov004_02293bc4
_LIT1: .word data_ov004_02293bd4
_LIT2: .word data_ov004_022095e0
_LIT3: .word func_ov004_021f7178
