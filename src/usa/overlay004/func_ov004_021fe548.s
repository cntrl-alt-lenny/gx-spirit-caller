; func_ov004_021fe548 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02293a18
        .extern func_ov004_021fe218
        .extern func_ov004_021fe2b0
        .extern func_ov004_021fe5c8
        .global func_ov004_021fe548
        .arm
func_ov004_021fe548:
    stmdb sp!, {r4, r5, r6, lr}
    ldr r3, _LIT0
    mov r6, r0
    mov r5, r1
    ldr r3, [r3, r6, lsl #0x2]
    mov r1, r5, lsl #0x3
    ldrh r1, [r3, r1]
    bl func_ov004_021fe2b0
    mov r1, #0x0
    mov r4, r0
    bl func_ov004_021fe218
    mov r2, r0
    mov r0, r6
    mov r1, r5
    bl func_ov004_021fe5c8
    mov r0, r4
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_02293a18
