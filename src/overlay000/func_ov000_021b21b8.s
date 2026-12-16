; func_ov000_021b21b8 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .extern func_ov000_021ae394
        .extern func_ov000_021b1e40
        .extern func_ov000_021b32f4
        .global func_ov000_021b21b8
        .arm
func_ov000_021b21b8:
    stmdb sp!, {r3, r4, r5, lr}
    mov r5, r0
    ldr r0, [r5, #0x4]
    bl func_ov000_021b32f4
    bl func_ov000_021b1e40
    mov r4, r0
    ldr r0, [r5, #0x8]
    bl func_ov000_021b32f4
    bl func_ov000_021b1e40
    mov r1, r4
    mov r2, r0
    ldr r0, [r5]
    ldr r3, _LIT0
    ldr r3, [r3, #0xf84]
    mov r3, r3, lsl #0x1a
    mov r3, r3, lsr #0x1e
    bl func_ov000_021ae394
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021c8c8c
