; func_ov004_021fcdbc - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02293a0c
        .global func_ov004_021fcdbc
        .arm
func_ov004_021fcdbc:
    ldr r0, _LIT0
    mov r1, #0xc
    ldr r0, [r0]
    strb r1, [r0, #0xa90]
    bx lr
_LIT0: .word data_ov004_02293a0c
