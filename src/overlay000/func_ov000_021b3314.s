; func_ov000_021b3314 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern Fill32
        .extern func_02005374
        .global func_ov000_021b3314
        .arm
func_ov000_021b3314:
    stmdb sp!, {r3, r4, r5, r6, r7, lr}
    mov r6, r0
    mov r7, r1
    mov r5, r2
    mov r1, r6
    mov r0, #0x0
    mov r2, #0x24
    mov r4, r3
    bl Fill32
    ldr r1, [r6, #0x1c]
    mov r0, r7, lsl #0x1a
    bic r1, r1, #0xfc0
    orr r2, r1, r0, lsr #0x14
    bic r1, r2, #0x3f000
    mov r0, r5, lsl #0x1a
    orr r0, r1, r0, lsr #0xe
    str r0, [r6, #0x1c]
    ldr r3, [sp, #0x20]
    ldr r2, [sp, #0x24]
    ldr r1, [sp, #0x28]
    ldr r0, [sp, #0x18]
    str r4, [r6, #0x10]
    str r0, [r6, #0x18]
    ldr r4, [r6, #0x1c]
    ldr r0, [sp, #0x2c]
    ldr ip, [sp, #0x1c]
    bic r5, r4, #0xfc0000
    mov r4, ip, lsl #0x1a
    orr r5, r5, r4, lsr #0x8
    bic r4, r5, #0x3f000000
    mov r3, r3, lsl #0x1a
    orr r3, r4, r3, lsr #0x2
    str r3, [r6, #0x1c]
    ldr r3, [r6, #0x20]
    and r2, r2, #0xf
    bic r3, r3, #0xf
    orr r3, r3, r2
    bic r2, r3, #0xf0
    mov r1, r1, lsl #0x1c
    orr r2, r2, r1, lsr #0x18
    bic r1, r2, #0xf00
    mov r0, r0, lsl #0x1c
    orr r1, r1, r0, lsr #0x14
    str r2, [r6, #0x20]
    ldr r0, _LIT0
    str r1, [r6, #0x20]
    str r0, [r6, #0x14]
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_LIT0: .word func_02005374
