; func_ov000_021b1888 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c40
        .extern func_02036590
        .global func_ov000_021b1888
        .arm
func_ov000_021b1888:
    stmdb sp!, {r4, lr}
    ldr r0, _LIT0
    ldr r4, _LIT1
    ldr r0, [r0, #0xfbc]
    cmp r0, #0x0
    ldmeqia sp!, {r4, pc}
    add r0, r4, #0x1000
    ldr r0, [r0, #0xf70]
    mov r1, #0x0
    bl func_02036590
    add r0, r4, #0x1000
    mov r1, #0x0
    str r1, [r0, #0xf70]
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov000_021c8c40
_LIT1: .word data_ov000_021c7c8c
