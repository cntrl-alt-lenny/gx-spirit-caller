; func_ov000_021b1910 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c40
        .global func_ov000_021b1910
        .arm
func_ov000_021b1910:
    ldr r1, _LIT0
    mov r0, r0, lsl #0x18
    ldr r2, [r1, #0xfc0]
    bic r2, r2, #0x3fc00
    orr r0, r2, r0, lsr #0xe
    str r0, [r1, #0xfc0]
    bx lr
_LIT0: .word data_ov000_021c8c40
