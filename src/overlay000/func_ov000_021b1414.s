; func_ov000_021b1414 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c40
        .global func_ov000_021b1414
        .arm
func_ov000_021b1414:
    ldr r0, _LIT0
    ldr r0, [r0, #0xfc0]
    mov r0, r0, lsl #0xb
    mov r0, r0, lsr #0x1f
    bx lr
_LIT0: .word data_ov000_021c8c40
