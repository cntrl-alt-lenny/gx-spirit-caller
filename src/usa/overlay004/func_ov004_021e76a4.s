; func_ov004_021e76a4 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_022938d8
        .global func_ov004_021e76a4
        .arm
func_ov004_021e76a4:
    ldr r0, _LIT0
    ldr r0, [r0]
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1c
    bx lr
_LIT0: .word data_ov004_022938d8
