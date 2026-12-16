; func_ov000_021b2d94 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .global func_ov000_021b2d94
        .arm
func_ov000_021b2d94:
    ldr r0, _LIT0
    ldr r0, [r0, #0xf7c]
    mov r0, r0, lsl #0x18
    movs r0, r0, lsr #0x18
    moveq r0, #0x1
    movne r0, #0x0
    bx lr
_LIT0: .word data_ov000_021c8c8c
