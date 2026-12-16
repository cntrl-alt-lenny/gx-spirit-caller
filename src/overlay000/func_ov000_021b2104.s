; func_ov000_021b2104 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c7c8c
        .extern func_ov000_021adc50
        .extern func_ov000_021b11f4
        .global func_ov000_021b2104
        .arm
func_ov000_021b2104:
    stmdb sp!, {r3, r4, r5, lr}
    mov r5, r0
    ldr r0, [r5]
    mvn r1, #0x0
    cmp r0, r1
    ldr r4, _LIT0
    bne .L_28
    mov r0, #0x0
    bl func_ov000_021adc50
    b .L_30
.L_28:
    bl func_ov000_021b11f4
    bl func_ov000_021adc50
.L_30:
    add r0, r4, #0x1000
    ldr r2, [r0, #0xf74]
    ldr r1, [r5, #0x4]
    bic r2, r2, #0x600000
    mov r1, r1, lsl #0x1e
    orr r1, r2, r1, lsr #0x9
    str r1, [r0, #0xf74]
    mov r0, #0x1
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021c7c8c
