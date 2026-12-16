; func_ov000_021b13b8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c40
        .extern func_02006c0c
        .extern func_ov000_021b12a4
        .global func_ov000_021b13b8
        .arm
func_ov000_021b13b8:
    stmdb sp!, {r3, lr}
    mov r1, #0x4
    mov r2, #0x0
    bl func_02006c0c
    bl func_ov000_021b12a4
    ldr r0, _LIT0
    ldr r1, [r0, #0xfc0]
    orr r1, r1, #0x40000
    str r1, [r0, #0xfc0]
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c8c40
