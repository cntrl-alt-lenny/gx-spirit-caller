; func_ov000_021b1c28 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .global func_ov000_021b1c28
        .arm
func_ov000_021b1c28:
    ldr r1, _LIT0
    ldr r2, [r0]
    ldr r3, [r1, #0xf80]
    mov r0, #0x1
    bic r3, r3, #0xff000000
    orr r2, r3, r2, lsl #0x18
    str r2, [r1, #0xf80]
    bx lr
_LIT0: .word data_ov000_021c8c8c
