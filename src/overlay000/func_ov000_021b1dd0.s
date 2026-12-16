; func_ov000_021b1dd0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_02105884
        .global func_ov000_021b1dd0
        .arm
func_ov000_021b1dd0:
    ldr r1, _LIT0
    ldmia r0, {r2, r3}
    mov r0, #0x1
    str r3, [r1, r2, lsl #0x2]
    bx lr
_LIT0: .word data_02105884
