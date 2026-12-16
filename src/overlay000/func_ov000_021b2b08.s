; func_ov000_021b2b08 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c7c8c
        .extern data_ov000_021c8c8c
        .extern func_020b3870
        .extern func_ov000_021ab520
        .extern func_ov000_021ab564
        .global func_ov000_021b2b08
        .arm
func_ov000_021b2b08:
    stmdb sp!, {r3, r4, r5, lr}
    ldr r2, _LIT0
    ldr r1, _LIT1
    ldr r3, [r2, #0xf78]
    ldr r5, [r2, #0xf74]
    mov r4, r3, lsl #0x18
    mov r4, r4, asr #0x18
    and r5, r5, r1
    mov r1, r4, lsl #0x18
    orr r1, r5, r1, lsr #0x1
    str r1, [r2, #0xf74]
    mov r5, r0
    ldr r0, [r5, #0x4]
    bic r1, r3, #0xff
    and r0, r0, #0xff
    orr r0, r1, r0
    str r0, [r2, #0xf78]
    ldr r0, [r2, #0xf7c]
    ldr r4, _LIT2
    bic r0, r0, #0xff
    orr r0, r0, #0xff
    str r0, [r2, #0xf7c]
    ldr r1, [r5, #0x8]
    mov r0, #0xff
    cmp r1, #0x0
    beq .L_6c
    bl func_020b3870
.L_6c:
    add r1, r4, #0x1000
    ldr r3, [r1, #0xf78]
    ldr r2, [r1, #0xf7c]
    bic r3, r3, #0xff000000
    orr r3, r3, r0, lsl #0x18
    bic r0, r2, #0x600
    str r3, [r1, #0xf78]
    str r0, [r1, #0xf7c]
    ldr r0, [r5]
    tst r0, #0xff
    beq .L_dc
    mov r0, #0x1
    mov r1, #0x3f
    bl func_ov000_021ab564
    ldr r1, [r5]
    mov r0, #0x1
    and r1, r1, #0xff
    orr r1, r1, #0x20
    bl func_ov000_021ab520
    add r0, r4, #0x1000
    ldr r2, [r0, #0xf7c]
    mov r1, r2, lsl #0x15
    mov r1, r1, lsr #0x1e
    orr r1, r1, #0x2
    bic r2, r2, #0x600
    mov r1, r1, lsl #0x1e
    orr r1, r2, r1, lsr #0x15
    str r1, [r0, #0xf7c]
.L_dc:
    ldr r0, [r5]
    movs r5, r0, asr #0x8
    beq .L_124
    mov r0, #0x0
    mov r1, #0x3f
    bl func_ov000_021ab564
    orr r1, r5, #0x20
    mov r0, #0x0
    bl func_ov000_021ab520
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
    bic r2, r2, #0x100
    str r2, [r1, #0xf7c]
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021c8c8c
_LIT1: .word 0x807fffff
_LIT2: .word data_ov000_021c7c8c
