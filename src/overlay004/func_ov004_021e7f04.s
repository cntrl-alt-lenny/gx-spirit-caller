; func_ov004_021e7f04 - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .global func_ov004_021e7f04
        .arm
func_ov004_021e7f04:
    ldr r2, _LIT0
    ldr r3, [r0]
    and r1, r1, r2
    ldr r2, [r0, #0x4]
    ldr r0, [r3, r1, lsl #0x2]
    add r0, r2, r0
    bx lr
_LIT0: .word 0x0000ffff
