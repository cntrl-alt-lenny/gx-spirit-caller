; func_ov004_021eb690 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293b90
        .global func_ov004_021eb690
        .arm
func_ov004_021eb690:
    ldr r0, _LIT0
    mov r1, #0x1
    strb r1, [r0]
    bx lr
_LIT0: .word data_ov004_02293b90
