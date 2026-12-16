; func_ov000_021b22f4 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c9c18
        .extern func_ov000_021ac8b0
        .global func_ov000_021b22f4
        .arm
func_ov000_021b22f4:
    stmdb sp!, {r3, lr}
    mov r3, r0
    ldr r1, [r3]
    ldr r2, _LIT0
    mov r0, #0xa0
    mla r0, r1, r0, r2
    ldr r1, [r3, #0x4]
    mov r2, #0x200
    bl func_ov000_021ac8b0
    mov r0, #0x1
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c9c18
