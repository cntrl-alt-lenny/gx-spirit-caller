; func_ov000_021b23b0 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c8c8c
        .extern data_ov000_021c9c18
        .extern func_ov000_021acaf8
        .extern func_ov000_021acc58
        .extern func_ov000_021af3b8
        .global func_ov000_021b23b0
        .arm
func_ov000_021b23b0:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r0, _LIT0
    ldr r4, _LIT1
    ldr r0, [r0, #0xf74]
    mov r5, #0x0
    mov r0, r0, lsl #0x9
    mov r6, r0, lsr #0x1e
.L_1c:
    tst r6, #0x1
    beq .L_40
    bl func_ov000_021af3b8
    cmp r0, #0x0
    ldr r0, [r4, #0x98]
    orrne r0, r0, #0x2000000
    strne r0, [r4, #0x98]
    biceq r0, r0, #0x2000000
    streq r0, [r4, #0x98]
.L_40:
    mov r0, r4
    mov r6, r6, asr #0x1
    bl func_ov000_021acaf8
    mov r0, r4
    bl func_ov000_021acc58
    add r5, r5, #0x1
    cmp r5, #0x2
    add r4, r4, #0xa0
    bcc .L_1c
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov000_021c8c8c
_LIT1: .word data_ov000_021c9c18
