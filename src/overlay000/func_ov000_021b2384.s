; func_ov000_021b2384 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c9c18
        .extern func_ov000_021ac890
        .global func_ov000_021b2384
        .arm
func_ov000_021b2384:
    stmdb sp!, {r3, lr}
    ldr r1, [r0]
    ldr r2, _LIT0
    mov r0, #0xa0
    mla r0, r1, r0, r2
    bl func_ov000_021ac890
    cmp r0, #0x0
    moveq r0, #0x1
    movne r0, #0x0
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c9c18
