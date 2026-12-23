; func_ov004_021f0174 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02209380
        .extern data_ov004_02293964
        .extern data_ov004_02293974
        .extern func_ov004_021f6f18
        .global func_ov004_021f0174
        .arm
func_ov004_021f0174:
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
_LIT0: .word data_ov004_02293964
_LIT1: .word data_ov004_02293974
_LIT2: .word data_ov004_02209380
_LIT3: .word func_ov004_021f6f18
