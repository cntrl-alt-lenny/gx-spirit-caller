; func_ov000_021b32f4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c9d58
        .global func_ov000_021b32f4
        .arm
func_ov000_021b32f4:
    ldr r1, _LIT0
    sub r0, r0, #0x1
    ldr r2, [r1]
    ldr r1, [r1, #0x4]
    ldr r0, [r2, r0, lsl #0x2]
    add r0, r1, r0
    bx lr
_LIT0: .word data_ov000_021c9d58
