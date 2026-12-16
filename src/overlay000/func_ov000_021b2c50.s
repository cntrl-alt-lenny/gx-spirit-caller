; func_ov000_021b2c50 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c8c
        .extern func_020b3870
        .extern func_ov000_021ab5d8
        .extern func_ov000_021ab62c
        .global func_ov000_021b2c50
        .arm
func_ov000_021b2c50:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r1, _LIT0
    mov r5, r0
    ldr r2, [r1, #0xf78]
    ldr r4, _LIT1
    mov r0, r2, lsl #0x8
    mov r0, r0, asr #0x18
    bic r2, r2, #0xff00
    mov r0, r0, lsl #0x18
    orr r2, r2, r0, lsr #0x10
    str r2, [r1, #0xf78]
    ldr r0, [r5, #0x4]
    bic r2, r2, #0xff0000
    mov r0, r0, lsl #0x18
    orr r0, r2, r0, lsr #0x8
    str r0, [r1, #0xf78]
    ldr r0, [r1, #0xf7c]
    bic r0, r0, #0xff
    orr r0, r0, #0xff
    str r0, [r1, #0xf7c]
    ldr r1, [r5, #0x8]
    mov r0, #0xff
    cmp r1, #0x0
    beq .L_64
    bl func_020b3870
.L_64:
    add r1, r4, #0x1000
    ldr r3, [r1, #0xf78]
    ldr r2, [r1, #0xf7c]
    bic r3, r3, #0xff000000
    orr r3, r3, r0, lsl #0x18
    bic r0, r2, #0x600
    str r3, [r1, #0xf78]
    str r0, [r1, #0xf7c]
    ldr r0, [r5]
    ands r6, r0, #0xff
    beq .L_d4
    mov r1, #0x3f
    mov r2, r1
    mov r0, #0x1
    bl func_ov000_021ab62c
    mov r1, r6
    mov r0, #0x1
    mov r2, #0x21
    bl func_ov000_021ab5d8
    add r0, r4, #0x1000
    ldr r2, [r0, #0xf7c]
    mov r1, r2, lsl #0x15
    mov r1, r1, lsr #0x1e
    orr r1, r1, #0x2
    bic r2, r2, #0x600
    mov r1, r1, lsl #0x1e
    orr r1, r2, r1, lsr #0x15
    str r1, [r0, #0xf7c]
.L_d4:
    ldr r0, [r5]
    movs r5, r0, asr #0x8
    beq .L_124
    mov r1, #0x3f
    mov r2, r1
    mov r0, #0x0
    bl func_ov000_021ab62c
    mov r1, r5
    mov r0, #0x0
    mov r2, #0x21
    bl func_ov000_021ab5d8
    add r0, r4, #0x1000
    ldr r2, [r0, #0xf7c]
    mov r1, r2, lsl #0x15
    mov r1, r1, lsr #0x1e
    orr r1, r1, #0x1
    bic r2, r2, #0x600
    mov r1, r1, lsl #0x1e
    orr r1, r2, r1, lsr #0x15
    str r1, [r0, #0xf7c]
.L_124:
    add r1, r4, #0x1000
    ldr r2, [r1, #0xf7c]
    mov r0, #0x1
    orr r2, r2, #0x100
    str r2, [r1, #0xf7c]
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov000_021c8c8c
_LIT1: .word data_ov000_021c7c8c
