; func_ov000_021b13f4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c40
        .global func_ov000_021b13f4
        .arm
func_ov000_021b13f4:
    ldr r1, _LIT0
    mov r0, r0, lsl #0x1f
    ldr r2, [r1, #0xfc0]
    bic r2, r2, #0x100000
    orr r0, r2, r0, lsr #0xb
    str r0, [r1, #0xfc0]
    bx lr
_LIT0: .word data_ov000_021c8c40
