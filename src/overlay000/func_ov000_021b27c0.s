; func_ov000_021b27c0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .extern func_ov000_021af4d8
        .global func_ov000_021b27c0
        .arm
func_ov000_021b27c0:
    stmdb sp!, {r3, lr}
    ldr r0, _LIT0
    ldr r1, [r0, #0xf80]
    ldr r0, [r0, #0xf7c]
    mov r3, r1, lsl #0x18
    mov r0, r0, lsl #0x4
    mov r2, r1, lsl #0x10
    mov r0, r0, lsr #0x18
    mov r1, r3, lsr #0x18
    mov r2, r2, lsr #0x18
    bl func_ov000_021af4d8
    mov r0, #0x1
    ldmia sp!, {r3, pc}
_LIT0: .word data_ov000_021c8c8c
