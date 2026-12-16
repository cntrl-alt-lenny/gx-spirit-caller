; func_ov000_021b27a8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .global func_ov000_021b27a8
        .arm
func_ov000_021b27a8:
    ldr r0, _LIT0
    ldr r0, [r0, #0xf80]
    mov r0, r0, lsl #0x18
    mov r0, r0, lsr #0x18
    bx lr
_LIT0: .word data_ov000_021c8c8c
