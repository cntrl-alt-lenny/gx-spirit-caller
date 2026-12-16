; func_ov000_021b1d3c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c7c8c
        .extern func_020057dc
        .extern func_02008024
        .extern func_02008888
        .extern func_02020ff8
        .extern func_ov000_021aecf8
        .global func_ov000_021b1d3c
        .arm
func_ov000_021b1d3c:
    stmdb sp!, {r4, lr}
    ldr r4, _LIT0
    bl func_ov000_021aecf8
    cmp r0, #0x0
    movne r0, #0x0
    ldmneia sp!, {r4, pc}
    bl func_02008024
    cmp r0, #0x0
    bne .L_2c
    ldr r0, _LIT1
    bl func_020057dc
.L_2c:
    bl func_02008888
    add r1, r4, #0x1000
    ldr r2, [r1, #0xf7c]
    mov r0, r0, lsl #0x1f
    bic r2, r2, #0x800
    orr r0, r2, r0, lsr #0x14
    str r0, [r1, #0xf7c]
    mov r0, #0x1
    ldmia sp!, {r4, pc}
_LIT0: .word data_ov000_021c7c8c
_LIT1: .word func_02020ff8
