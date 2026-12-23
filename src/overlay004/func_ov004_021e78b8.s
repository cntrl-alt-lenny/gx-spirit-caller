; func_ov004_021e78b8 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b38
        .global func_ov004_021e78b8
        .arm
func_ov004_021e78b8:
    ldr r0, _LIT0
    ldr r0, [r0]
    mov r0, r0, lsl #0x1c
    mov r0, r0, lsr #0x1c
    bx lr
_LIT0: .word data_ov004_02293b38
