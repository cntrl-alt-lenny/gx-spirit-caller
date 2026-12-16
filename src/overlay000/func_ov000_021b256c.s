; func_ov000_021b256c - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov013_021cbc3c
        .extern func_ov000_021ab4bc
        .extern func_ov000_021ab4ec
        .extern func_ov000_021ab5d8
        .extern func_ov000_021ab688
        .extern func_ov000_021ab8f8
        .extern func_ov000_021af560
        .extern func_ov000_021b24d8
        .global func_ov000_021b256c
        .arm
func_ov000_021b256c:
    stmdb sp!, {r4, r5, r6, lr}
    mov r5, r1
    mov r6, r0
    mov r0, r5
    mov r4, r2
    bl func_ov000_021b24d8
    ldr r2, _LIT0
    mov r1, r0, lsl #0x1d
    ldr r3, [r2, #0x168]
    mov r0, #0x1
    bic r3, r3, #0x1c0000
    orr r3, r3, r1, lsr #0xb
    mov r1, r0
    str r3, [r2, #0x168]
    bl func_ov000_021ab4ec
    bl func_ov000_021ab8f8
    mov r0, r6
    mov r1, r5
    mov r2, r4
    bl func_ov000_021af560
    mov r0, #0x1
    mov r1, #0x2
    bl func_ov000_021ab4bc
    ldr r2, _LIT0
    mov r0, #0x1
    ldr r3, [r2, #0x170]
    mov r1, r0
    bic r3, r3, #0xff
    orr r3, r3, #0xff
    str r3, [r2, #0x170]
    bl func_ov000_021ab4bc
    mov r0, #0x1
    mov r1, r0
    mov r2, #0x2
    bl func_ov000_021ab5d8
    mov r0, #0x1
    mov r1, #0x0
    mov r2, #0x10
    bl func_ov000_021ab688
    ldr r0, _LIT0
    ldr r1, [r0, #0x15c]
    bic r1, r1, #0xff0000
    orr r1, r1, #0x20000
    str r1, [r0, #0x15c]
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov013_021cbc3c
