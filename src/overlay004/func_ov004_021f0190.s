; func_ov004_021f0190 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02293bc8
        .global func_ov004_021f0190
        .arm
func_ov004_021f0190:
    ldr r1, _LIT0
    strb r0, [r1]
    bx lr
_LIT0: .word data_ov004_02293bc8
