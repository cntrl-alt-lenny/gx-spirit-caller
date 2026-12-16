; func_ov000_021b2198 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .global func_ov000_021b2198
        .arm
func_ov000_021b2198:
    ldr r1, _LIT0
    mov r0, r0, lsl #0x1e
    ldr r2, [r1, #0xf84]
    bic r2, r2, #0x30
    orr r0, r2, r0, lsr #0x1a
    str r0, [r1, #0xf84]
    bx lr
_LIT0: .word data_ov000_021c8c8c
