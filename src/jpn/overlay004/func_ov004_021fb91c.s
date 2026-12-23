; func_ov004_021fb91c - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a08
        .extern func_0209f810
        .global func_ov004_021fb91c
        .arm
func_ov004_021fb91c:
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldr r3, [r2]
    ldr ip, _LIT2
    mov r2, r0
    add r0, r3, r1
    add r1, r3, #0x1c00
    bx ip
_LIT0: .word data_ov004_02293a08
_LIT1: .word 0x000013e0
_LIT2: .word func_0209f810
