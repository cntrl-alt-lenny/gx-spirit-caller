; func_ov000_021b4e1c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .global func_ov000_021b4e1c
        .arm
func_ov000_021b4e1c:
    ldr r3, [r0]
    mov r0, #0xc
    mla r2, r1, r0, r3
    ldr r1, [r2, #0x8]
    mov r1, r1, asr #0x14
    mla r0, r1, r0, r3
    bx lr
