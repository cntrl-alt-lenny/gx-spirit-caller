; func_ov000_021b2420 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021c9c18
        .extern func_ov000_021aca28
        .global func_ov000_021b2420
        .arm
func_ov000_021b2420:
    stmdb sp!, {r3, r4, r5, lr}
    ldr r5, _LIT0
    mov r4, #0x0
.L_c:
    mov r0, r5
    bl func_ov000_021aca28
    add r4, r4, #0x1
    cmp r4, #0x2
    add r5, r5, #0xa0
    bcc .L_c
    ldmia sp!, {r3, r4, r5, pc}
_LIT0: .word data_ov000_021c9c18
