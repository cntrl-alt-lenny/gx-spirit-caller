; func_ov000_021b215c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .extern func_ov000_021adc50
        .extern func_ov000_021b32f4
        .global func_ov000_021b215c
        .arm
func_ov000_021b215c:
    stmdb sp!, {r4, lr}
    mov r4, r0
    ldr r0, [r4]
    bl func_ov000_021b32f4
    bl func_ov000_021adc50
    ldr r0, _LIT0
    ldr r1, [r4, #0x4]
    ldr r2, [r0, #0xf74]
    mov r1, r1, lsl #0x1e
    bic r2, r2, #0x600000
    orr r1, r2, r1, lsr #0x9
    str r1, [r0, #0xf74]
    mov r0, #0x1
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov000_021c8c8c
