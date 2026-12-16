; func_ov000_021b3838 - byte-exact ARM disassembly of EUR overlay 0.

        .text
        .extern data_ov000_021b63bc
        .extern func_0208b980
        .extern func_0208bca4
        .global func_ov000_021b3838
        .arm
func_ov000_021b3838:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x44
    ldr r5, [r1]
    mov r4, r0
    str r5, [sp, #0x4]
    ldr r0, [r1, #0x4]
    mov ip, #0x0
    str r0, [sp, #0x8]
    ldr r0, [r1, #0x8]
    ldr lr, [sp, #0x50]
    str ip, [sp, #0x10]
    str r0, [sp, #0xc]
    ldr r0, [r3]
    add r1, sp, #0x4
    str r0, [sp, #0x14]
    ldr r5, [r3, #0x4]
    ldr r0, _LIT0
    str r5, [sp, #0x18]
    ldr r3, [r3, #0x8]
    str ip, [sp, #0x20]
    str r3, [sp, #0x1c]
    ldr r3, [r2]
    str r3, [sp, #0x24]
    ldr r3, [r2, #0x4]
    str r3, [sp, #0x28]
    ldr r3, [r2, #0x8]
    mov r2, r1
    str ip, [sp, #0x30]
    str r3, [sp, #0x2c]
    ldr r3, [lr]
    str r3, [sp, #0x34]
    ldr r3, [lr, #0x4]
    str r3, [sp, #0x38]
    ldr r3, [lr, #0x8]
    str r3, [sp, #0x3c]
    str ip, [sp, #0x40]
    bl func_0208b980
    ldr ip, [sp, #0x54]
    add r0, sp, #0x4
    smull r2, r1, ip, ip
    adds r2, r2, #0x800
    adc r1, r1, #0x0
    mov r3, r2, lsr #0xc
    orr r3, r3, r1, lsl #0x14
    smull r2, r1, r3, ip
    adds r2, r2, #0x800
    adc r1, r1, #0x0
    mov r2, r2, lsr #0xc
    orr r2, r2, r1, lsl #0x14
    mov r1, r0
    str ip, [sp]
    bl func_0208bca4
    add r0, sp, #0x34
    ldmia r0, {r0, r1, r2}
    stmia r4, {r0, r1, r2}
    add sp, sp, #0x44
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov000_021b63bc
