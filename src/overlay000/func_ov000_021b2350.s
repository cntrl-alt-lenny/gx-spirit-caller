; func_ov000_021b2350 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c9c18
        .extern func_ov000_021acdcc
        .global func_ov000_021b2350
        .arm
func_ov000_021b2350:
    stmdb sp!, {r3, lr}
    mov r3, r0
    ldr r1, [r3]
    ldr r2, _LIT0
    mov r0, #0xa0
    mla r0, r1, r0, r2
    ldmib r3, {r1, r2, r3}
    mov r1, r1, lsl #0xc
    mov r2, r2, lsl #0xc
    bl func_ov000_021acdcc
    mov r0, #0x1
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c9c18
